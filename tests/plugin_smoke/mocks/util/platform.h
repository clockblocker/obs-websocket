#pragma once

#include <chrono>
#include <cstdint>
#include <thread>

struct os_cpu_usage_info {
	double pct = 12.5;
};
typedef struct os_cpu_usage_info os_cpu_usage_info_t;

static inline os_cpu_usage_info_t *os_cpu_usage_info_start(void) { return new os_cpu_usage_info_t{}; }
static inline double os_cpu_usage_info_query(os_cpu_usage_info_t *info) { return info ? info->pct : 0.0; }
static inline void os_cpu_usage_info_destroy(os_cpu_usage_info_t *info) { delete info; }

static inline uint64_t os_get_proc_resident_size(void) { return 256ULL * 1024ULL * 1024ULL; }
static inline uint64_t os_get_free_disk_space(const char *) { return 50000ULL * 1024ULL * 1024ULL; }
static inline uint64_t os_gettime_ns(void)
{
	return static_cast<uint64_t>(
		std::chrono::duration_cast<std::chrono::nanoseconds>(
			std::chrono::steady_clock::now().time_since_epoch())
			.count());
}
static inline void os_sleep_ms(uint32_t ms)
{
	if (ms > 0)
		std::this_thread::sleep_for(std::chrono::milliseconds(ms));
}
