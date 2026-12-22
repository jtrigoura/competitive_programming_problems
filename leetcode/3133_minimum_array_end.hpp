#pragma once

// Every element must contain the bits of x. Counting up in the zero bits of x gives the
// smallest increasing array, so write n - 1 into those bits.
inline long long minEnd(int n, int x)
{
    long long result = x;
    long long remaining = n - 1;
    for (long long bit = 1; remaining > 0; bit <<= 1) {
        if (x & bit)
            continue;
        if (remaining & 1)
            result |= bit;
        remaining >>= 1;
    }
    return result;
}
