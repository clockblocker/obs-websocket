#pragma once

#include <cstdint>

static inline uint64_t util_mul_div64(uint64_t num, uint64_t mul, uint64_t div)
{
	if (div == 0)
		return 0;
	return static_cast<uint64_t>((static_cast<unsigned __int128>(num) * mul) / div);
}
