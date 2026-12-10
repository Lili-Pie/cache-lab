/*
 * solver.c - Starter for Cache Lab Bonus.
 * solve() is called once per mystery cache. See solver.h and README.md.
 */
#include "solver.h"

void solve(void)
{
    int b = 0, s = 9, E = 16;
    int policy = POLICY_LRU, write_allocate;
    int i, n, trial, hits;
    uint32_t stride;

    // 1. Find block size
    cache_flush();
    cache_load(0);
    while (b < 31 && cache_load(1u << b))
        b++;

    // 2. Find associativity E
    stride = 1u << (b + 9);

    for (n = 1; n <= 16; n++) {
        cache_flush();

        for (i = 0; i <= n; i++)
            cache_load(i * stride);

        for (i = 0; i <= n; i++)
            if (!cache_load(i * stride))
                break;

        if (i <= n) {
            E = n;
            break;
        }
    }

    // 3. Find number of set bits s
    for (s = 0; s <= 9; s++) {
        stride = 1u << (b + s);
        cache_flush();

        for (i = 0; i <= E; i++)
            cache_load(i * stride);

        for (i = 0; i <= E; i++)
            if (!cache_load(i * stride))
                break;

        if (i <= E)
            break;
    }

    // 4. Find write allocation
    cache_flush();
    cache_store(0);
    write_allocate = cache_load(0);

    // 5. Find replacement policy
    if (E > 1) {
        stride = 1u << (b + s);
        hits = 0;

        for (trial = 0; trial < 512; trial++) {
            cache_flush();

            for (i = 0; i < E; i++)
                cache_load(i * stride);

            cache_load(0);
            cache_load(E * stride);
            hits += cache_load(0);
        }

        if (hits == 512)
            policy = POLICY_LRU;
        else if (hits == 0)
            policy = POLICY_FIFO;
        else
            policy = POLICY_RANDOM;
    }

    report(b, s, E, policy, write_allocate);
}
