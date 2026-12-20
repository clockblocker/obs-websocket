// End-to-end compatibility test exercising the unmodified community client
// `obs-websocket-js` (both `obs-websocket-js/json` and `obs-websocket-js/msgpack`)
// against the real compiled obs-websocket C++ protocol engine + request/event handlers.
//
// Usage:
//   NODE_PATH=/tmp/obs-ws-js-e2e/node_modules node tests/plugin_smoke/e2e_obs_websocket_js.mjs <path-to-obs-ws-loopback-server>

import assert from 'node:assert/strict';
import { spawn } from 'node:child_process';
import { readFileSync } from 'node:fs';
import { createRequire } from 'node:module';

const catalogPath = new URL('../../docs/generated/protocol.json', import.meta.url);
const catalogRequests = JSON.parse(readFileSync(catalogPath, 'utf8')).requests.map((r) => r.requestType);

const serverBin = process.argv[2];
if (!serverBin) {
  console.error('Usage: node e2e_obs_websocket_js.mjs <path-to-obs-ws-loopback-server>');
  process.exit(2);
}

const require = createRequire(import.meta.url);
const { default: OBSWebSocketJson } = require('obs-websocket-js/json');
const { default: OBSWebSocketMsgPack } = require('obs-websocket-js/msgpack');

const PASSWORD = 'obs-v5-reflect-cpp-e2e-secret';

function startServer() {
  return new Promise((resolve, reject) => {
    const proc = spawn(serverBin, ['--port', '0', '--password', PASSWORD], {
      stdio: ['ignore', 'pipe', 'inherit'],
    });
    let buf = '';
    const onData = (chunk) => {
      buf += chunk.toString('utf8');
      const m = buf.match(/^READY (\d+)\n/m);
      if (m) {
        proc.stdout.off('data', onData);
        resolve({ proc, port: Number(m[1]) });
      }
    };
    proc.stdout.on('data', onData);
    proc.once('exit', (code) => reject(new Error(`Server exited early with code ${code}`)));
  });
}

async function runSuite(label, ClientCtor, port, sceneSuffix) {
  const url = `ws://127.0.0.1:${port}`;

  // 1. Verify wrong password is rejected with OBS close code 4009 (AuthenticationFailed)
  {
    const badClient = new ClientCtor();
    let failed = false;
    try {
      await badClient.connect(url, 'wrong-password');
    } catch (err) {
      failed = true;
      assert.equal(err.code, 4009, `${label}: expected close code 4009, got ${err.code}`);
    }
    assert.ok(failed, `${label}: wrong password should have failed`);
  }

  // 2. Connect with real SHA-256 challenge/salt authentication
  const obs = new ClientCtor();
  const helloInfo = await obs.connect(url, PASSWORD);
  assert.equal(helloInfo.negotiatedRpcVersion, 1, `${label}: rpcVersion`);

  try {
    // 3. GetVersion & GetStats (rfl::Extend)
    const ver = await obs.call('GetVersion');
    assert.equal(ver.obsVersion, '31.0.2');
    assert.equal(ver.obsWebSocketVersion, '5.7.6');
    const availSet = new Set(ver.availableRequests);
    assert.equal(availSet.size, ver.availableRequests.length, `${label}: duplicate availableRequests`);
    assert.ok(availSet.size >= catalogRequests.length, `${label}: availableRequests smaller than catalog`);
    for (const reqType of catalogRequests) {
      assert.ok(availSet.has(reqType), `${label}: missing catalog request ${reqType}`);
    }

    const stats = await obs.call('GetStats');
    assert.equal(stats.activeFps, 60);
    assert.equal(typeof stats.webSocketSessionIncomingMessages, 'number');
    assert.equal(typeof stats.webSocketSessionOutgoingMessages, 'number');

    // 4. GetCanvasList & GetSceneList (main + non-main canvas)
    const canvases = await obs.call('GetCanvasList');
    assert.equal(canvases.canvases.length, 2);

    const mainScenes = await obs.call('GetSceneList');
    assert.equal(mainScenes.currentProgramSceneName, 'Scene 1');
    assert.equal(mainScenes.currentPreviewSceneName, 'Scene 2');

    const vertScenes = await obs.call('GetSceneList', { canvasUuid: 'canvas-vertical' });
    assert.equal(vertScenes.currentProgramSceneName, null);
    assert.equal(vertScenes.currentPreviewSceneName, null);

    // 5. Event reception: CreateScene -> SceneCreated, BroadcastCustomEvent -> CustomEvent, RecordStateChanged -> null vs string outputPath
    const receivedEvents = [];
    const waitForEvent = (eventName) =>
      new Promise((resolve, reject) => {
        const timer = setTimeout(() => reject(new Error(`${label}: timed out waiting for ${eventName}`)), 3000);
        obs.once(eventName, (data) => {
          clearTimeout(timer);
          receivedEvents.push({ eventName, data });
          resolve(data);
        });
      });

    const newSceneName = `E2E_Scene_${sceneSuffix}`;
    const pSceneCreated = waitForEvent('SceneCreated');
    const created = await obs.call('CreateScene', { sceneName: newSceneName });
    assert.ok(created.sceneUuid);
    const evSceneCreated = await pSceneCreated;
    assert.equal(evSceneCreated.sceneName, newSceneName);
    assert.equal(evSceneCreated.isGroup, false);

    const pCustom = waitForEvent('CustomEvent');
    await obs.call('BroadcastCustomEvent', { eventData: { transport: label, ok: true, seq: 7 } });
    const evCustom = await pCustom;
    assert.deepEqual(evCustom, { transport: label, ok: true, seq: 7 });

    const pRecStart = waitForEvent('RecordStateChanged');
    await obs.call('StartRecord');
    const evRecStart = await pRecStart;
    assert.equal(evRecStart.outputActive, true);
    assert.equal(evRecStart.outputState, 'OBS_WEBSOCKET_OUTPUT_STARTED');
    assert.ok(typeof evRecStart.outputPath === 'string' && evRecStart.outputPath.length > 0);

    const pRecPause = waitForEvent('RecordStateChanged');
    await obs.call('PauseRecord');
    const evRecPause = await pRecPause;
    assert.equal(evRecPause.outputState, 'OBS_WEBSOCKET_OUTPUT_PAUSED');
    assert.equal(evRecPause.outputPath, null);

    const pRecStop = waitForEvent('RecordStateChanged');
    await obs.call('StopRecord');
    const evRecStop = await pRecStop;
    assert.equal(evRecStop.outputState, 'OBS_WEBSOCKET_OUTPUT_STOPPED');
    assert.ok(typeof evRecStop.outputPath === 'string');

    // 6. Inputs: GetInputAudioTracks / SetInputAudioTracks ("1".."6" wire renames)
    const pTracks = waitForEvent('InputAudioTracksChanged');
    await obs.call('SetInputAudioTracks', {
      inputName: 'Mic/Aux',
      inputAudioTracks: { '1': true, '4': true },
    });
    const evTracks = await pTracks;
    assert.equal(evTracks.inputAudioTracks['1'], true);
    assert.equal(evTracks.inputAudioTracks['4'], true);

    // 7. Filters: GetSourceFilter (rfl::Omit<"filterName">)
    const filter = await obs.call('GetSourceFilter', { sourceName: 'Mic/Aux', filterName: 'Gain' });
    assert.equal(filter.filterName, undefined);
    assert.equal(filter.filterKind, 'gain_filter');
    assert.equal(filter.filterSettings.db, 3.5);

    // 8. SceneItems: SetSceneItemTransform + SetSceneItemIndex -> SceneItemListReindexed (rfl::Pick)
    await obs.call('SetSceneItemTransform', {
      sceneName: 'Scene 1',
      sceneItemId: 1,
      sceneItemTransform: { positionX: 250, positionY: 125, rotation: 15 },
    });
    const tr = await obs.call('GetSceneItemTransform', { sceneName: 'Scene 1', sceneItemId: 1 });
    assert.equal(tr.sceneItemTransform.positionX, 250);
    assert.equal(tr.sceneItemTransform.rotation, 15);

    const pReindexed = waitForEvent('SceneItemListReindexed');
    await obs.call('SetSceneItemIndex', { sceneName: 'Scene 1', sceneItemId: 1, sceneItemIndex: 0 });
    const evReindexed = await pReindexed;
    assert.equal(evReindexed.sceneItems.length, 2);
    assert.deepEqual(Object.keys(evReindexed.sceneItems[0]).sort(), ['sceneItemId', 'sceneItemIndex']);

    // 9. Tri-state SetSceneSceneTransitionOverride (set + clear with null)
    await obs.call('SetSceneSceneTransitionOverride', {
      sceneName: 'Scene 1',
      transitionName: 'Fade',
      transitionDuration: 450,
    });
    const ov1 = await obs.call('GetSceneSceneTransitionOverride', { sceneName: 'Scene 1' });
    assert.equal(ov1.transitionName, 'Fade');
    assert.equal(ov1.transitionDuration, 450);

    await obs.call('SetSceneSceneTransitionOverride', {
      sceneName: 'Scene 1',
      transitionName: null,
      transitionDuration: null,
    });
    const ov2 = await obs.call('GetSceneSceneTransitionOverride', { sceneName: 'Scene 1' });
    assert.equal(ov2.transitionName, null);
    assert.equal(ov2.transitionDuration, null);

    // 10. Exact validation error codes (402 out-of-range, 403 empty, 600 not found)
    await assert.rejects(
      () => obs.call('SetSceneItemTransform', {
        sceneName: 'Scene 1',
        sceneItemId: 1,
        sceneItemTransform: { positionX: 100000 },
      }),
      (err) => err.code === 402
    );
    await assert.rejects(
      () => obs.call('CreateScene', { sceneName: '' }),
      (err) => err.code === 403
    );
    await assert.rejects(
      () => obs.call('GetInputSettings', { inputName: 'NonExistentInput' }),
      (err) => err.code === 600
    );

    // 11. RequestBatch with variables, outputVariables -> inputVariables chaining, Sleep, haltOnFailure
    const batchResults = await obs.callBatch(
      [
        {
          requestType: 'CreateScene',
          requestData: { sceneName: `Batch_${sceneSuffix}` },
          outputVariables: { batchSceneUuid: 'sceneUuid' },
        },
        {
          requestType: 'Sleep',
          requestData: { sleepMillis: 1 },
        },
        {
          requestType: 'GetSceneItemList',
          inputVariables: { sceneUuid: 'batchSceneUuid' },
        },
      ],
      { haltOnFailure: true, executionType: 0 }
    );
    assert.equal(batchResults.length, 3);
    assert.ok(batchResults.every((r) => r.requestStatus.result === true && r.requestStatus.code === 100));

    // 12. Reidentify
    await obs.reidentify({ eventSubscriptions: 1 });

    console.log(`[PASS] obs-websocket-js (${label}): auth, 12 request flows, batch, validation errors, and ${receivedEvents.length} live events verified!`);
  } finally {
    await obs.disconnect();
  }
}

const { proc, port } = await startServer();
try {
  await runSuite('obswebsocket.json', OBSWebSocketJson, port, 'JSON');
  await runSuite('obswebsocket.msgpack', OBSWebSocketMsgPack, port, 'MSGPACK');
  console.log('ALL obs-websocket-js JSON + MsgPack E2E tests PASSED!');
} finally {
  proc.kill('SIGTERM');
  await new Promise((resolve) => proc.once('exit', resolve));
}
