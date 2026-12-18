#pragma once

#include <cassert>
#include <cstdarg>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>

#ifdef __cplusplus
extern "C" {
#endif

enum {
	LOG_ERROR = 100,
	LOG_WARNING = 200,
	LOG_INFO = 300,
	LOG_DEBUG = 400,
};

#define UNUSED_PARAMETER(param) (void)(param)

static inline void blog(int level, const char *format, ...)
{
	(void)level;
	(void)format;
}

static inline void *bmalloc(size_t size) { return std::malloc(size ? size : 1); }
static inline void *bzalloc(size_t size) { return std::calloc(1, size ? size : 1); }
static inline void bfree(void *ptr) { std::free(ptr); }
static inline char *bstrdup(const char *str)
{
	if (!str)
		return nullptr;
	size_t n = std::strlen(str) + 1;
	char *out = static_cast<char *>(std::malloc(n));
	if (out)
		std::memcpy(out, str, n);
	return out;
}

#ifdef __cplusplus
}
#endif
