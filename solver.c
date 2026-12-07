/*
 * solver.c - Cache Lab Bonus.
 * solve() is called once per mystery cache. See solver.h and README.md.
 */
#include "solver.h"

void solve(void)
{
    int b = 0;
    cache_flush();
    cache_load(0);
    while (b < 31 && cache_load(1u << b)) b++;

    uint32_t stride = 1u << (b + 9);
    int E = 1;
    while(1) {
        cache_flush();
        for (int i = 0; i <= E; i++)
            cache_load(i * stride);
        int tag = 0;
        for(int i = 0; i <= E; i++)
            if(!cache_load(i * stride)) {
                tag = 1;
                break;
            }
        if(tag) break;
        E++;
    }

    int s = 0;
    while(1) {
        uint32_t gap = 1u << (b + s);
        cache_flush();
        for (int i = 0; i <= E; ++i)
            cache_load(i * gap);
        int tag = 0;
        for(int i = 0; i <= E; i++)
            if(!cache_load(i * gap)) {
                tag = 1;
                break;
            }
        if(tag) break;
        s++;
    }

    cache_flush();
    cache_store(0);
    int write_allocate = cache_load(0);
    int policy = POLICY_LRU;
    if(E == 1) {
        report(b, s, E, policy, write_allocate);
        return;
    }
    int lru_possible = 1;
    int fifo_possible = 1;
    for (int probe = 0; probe <= 1; probe++) {
        for (int trial = 0; trial < 64; trial++) {
            cache_flush();
            for (int i = 0; i < E; i++)
                cache_load(i * stride);
            cache_load(0);
            cache_load(E * stride);
            int hit = cache_load(probe * stride);
            if (hit != (probe == 0))
                lru_possible = 0;
            if (hit != (probe == 1))
                fifo_possible = 0;
        }
    }
    if (fifo_possible)
        policy = POLICY_FIFO;
    else if (!lru_possible && !fifo_possible)
        policy = POLICY_RANDOM;
    report(b, s, E, policy, write_allocate);
}
