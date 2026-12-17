#pragma once

#include <string>

#include <obs.h>

template <typename T, void (*addref)(T), void (*release)(T)>
class OBSRef {
	T val = nullptr;

	inline OBSRef &Replace(T valIn)
	{
		addref(valIn);
		release(val);
		val = valIn;
		return *this;
	}

	struct TakeOwnership {};
	inline OBSRef(T valIn, TakeOwnership) : val(valIn) {}

public:
	inline OBSRef() = default;
	inline OBSRef(T valIn) : val(valIn) { addref(val); }
	inline OBSRef(const OBSRef &ref) : val(ref.val) { addref(val); }
	inline OBSRef(OBSRef &&ref) noexcept : val(ref.val) { ref.val = nullptr; }
	inline ~OBSRef() { release(val); }

	inline OBSRef &operator=(T valIn) { return Replace(valIn); }
	inline OBSRef &operator=(const OBSRef &ref)
	{
		if (this != &ref)
			Replace(ref.val);
		return *this;
	}
	inline OBSRef &operator=(OBSRef &&ref) noexcept
	{
		if (this != &ref) {
			release(val);
			val = ref.val;
			ref.val = nullptr;
		}
		return *this;
	}

	inline operator T() const { return val; }
	inline T Get() const { return val; }
	inline bool operator==(T p) const { return val == p; }
	inline bool operator!=(T p) const { return val != p; }
	inline explicit operator bool() const { return val != nullptr; }

	static inline OBSRef Adopt(T valIn) { return OBSRef(valIn, TakeOwnership{}); }
};

template <typename T, void (*release)(T)>
class OBSAutoRelease {
	T val = nullptr;

public:
	inline OBSAutoRelease() = default;
	inline OBSAutoRelease(T valIn) : val(valIn) {}
	inline OBSAutoRelease(const OBSAutoRelease &) = delete;
	inline OBSAutoRelease &operator=(const OBSAutoRelease &) = delete;
	inline OBSAutoRelease(OBSAutoRelease &&other) noexcept : val(other.val) { other.val = nullptr; }
	inline OBSAutoRelease &operator=(OBSAutoRelease &&other) noexcept
	{
		if (this != &other) {
			release(val);
			val = other.val;
			other.val = nullptr;
		}
		return *this;
	}
	inline ~OBSAutoRelease() { release(val); }

	inline OBSAutoRelease &operator=(T valIn)
	{
		release(val);
		val = valIn;
		return *this;
	}

	inline operator T() const { return val; }
	inline T Get() const { return val; }
	inline explicit operator bool() const { return val != nullptr; }
};

inline void obs_source_addref_helper(obs_source_t *s) { (void)obs_source_get_ref(s); }
inline void obs_scene_addref_helper(obs_scene_t *s) { (void)obs_scene_get_ref(s); }
inline void obs_canvas_addref_helper(obs_canvas_t *c) { (void)obs_canvas_get_ref(c); }
inline void obs_output_addref_helper(obs_output_t *o) { (void)obs_output_get_ref(o); }
inline void obs_encoder_addref_helper(obs_encoder_t *e) { (void)obs_encoder_get_ref(e); }
inline void obs_service_addref_helper(obs_service_t *s) { (void)obs_service_get_ref(s); }

using OBSSource = OBSRef<obs_source_t *, obs_source_addref_helper, obs_source_release>;
using OBSSourceAutoRelease = OBSAutoRelease<obs_source_t *, obs_source_release>;
using OBSWeakSource = OBSRef<obs_weak_source_t *, obs_weak_source_addref, obs_weak_source_release>;
using OBSWeakSourceAutoRelease = OBSAutoRelease<obs_weak_source_t *, obs_weak_source_release>;

using OBSScene = OBSRef<obs_scene_t *, obs_scene_addref_helper, obs_scene_release>;
using OBSSceneAutoRelease = OBSAutoRelease<obs_scene_t *, obs_scene_release>;
using OBSSceneItem = OBSRef<obs_sceneitem_t *, obs_sceneitem_addref, obs_sceneitem_release>;
using OBSSceneItemAutoRelease = OBSAutoRelease<obs_sceneitem_t *, obs_sceneitem_release>;

using OBSCanvas = OBSRef<obs_canvas_t *, obs_canvas_addref_helper, obs_canvas_release>;
using OBSCanvasAutoRelease = OBSAutoRelease<obs_canvas_t *, obs_canvas_release>;

using OBSData = OBSRef<obs_data_t *, obs_data_addref, obs_data_release>;
using OBSDataAutoRelease = OBSAutoRelease<obs_data_t *, obs_data_release>;
using OBSDataArray = OBSRef<obs_data_array_t *, obs_data_array_addref, obs_data_array_release>;
using OBSDataArrayAutoRelease = OBSAutoRelease<obs_data_array_t *, obs_data_array_release>;

using OBSOutput = OBSRef<obs_output_t *, obs_output_addref_helper, obs_output_release>;
using OBSOutputAutoRelease = OBSAutoRelease<obs_output_t *, obs_output_release>;
using OBSWeakOutput = OBSRef<obs_weak_output_t *, obs_weak_output_addref, obs_weak_output_release>;
using OBSWeakOutputAutoRelease = OBSAutoRelease<obs_weak_output_t *, obs_weak_output_release>;

using OBSEncoder = OBSRef<obs_encoder_t *, obs_encoder_addref_helper, obs_encoder_release>;
using OBSEncoderAutoRelease = OBSAutoRelease<obs_encoder_t *, obs_encoder_release>;
using OBSWeakEncoder = OBSRef<obs_weak_encoder_t *, obs_weak_encoder_addref, obs_weak_encoder_release>;
using OBSWeakEncoderAutoRelease = OBSAutoRelease<obs_weak_encoder_t *, obs_weak_encoder_release>;

using OBSService = OBSRef<obs_service_t *, obs_service_addref_helper, obs_service_release>;
using OBSServiceAutoRelease = OBSAutoRelease<obs_service_t *, obs_service_release>;
using OBSWeakService = OBSRef<obs_weak_service_t *, obs_weak_service_addref, obs_weak_service_release>;
using OBSWeakServiceAutoRelease = OBSAutoRelease<obs_weak_service_t *, obs_weak_service_release>;

class OBSSignal {
	signal_handler_t *handler = nullptr;
	std::string signal;
	signal_callback_t callback = nullptr;
	void *data = nullptr;

public:
	OBSSignal() = default;
	OBSSignal(signal_handler_t *sh, const char *sig, signal_callback_t cb, void *d)
	{
		Connect(sh, sig, cb, d);
	}
	OBSSignal(const OBSSignal &) = delete;
	OBSSignal &operator=(const OBSSignal &) = delete;
	OBSSignal(OBSSignal &&other) noexcept
		: handler(other.handler), signal(std::move(other.signal)), callback(other.callback), data(other.data)
	{
		other.handler = nullptr;
		other.callback = nullptr;
		other.data = nullptr;
	}
	~OBSSignal() { Disconnect(); }

	void Connect(signal_handler_t *sh, const char *sig, signal_callback_t cb, void *d)
	{
		Disconnect();
		if (sh && sig && cb) {
			handler = sh;
			signal = sig;
			callback = cb;
			data = d;
			signal_handler_connect(handler, signal.c_str(), callback, data);
		}
	}

	void Disconnect()
	{
		if (handler && callback) {
			signal_handler_disconnect(handler, signal.c_str(), callback, data);
		}
		handler = nullptr;
		callback = nullptr;
		data = nullptr;
		signal.clear();
	}
};
