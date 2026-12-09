#include "solver.h"

#define MAX_LINES 8192

static int all_hit(int K,int shift)
{
    int i;

    cache_flush();
    for (i=0;i<K;i++) cache_load((uint32_t)i<<shift);
    for (i=0;i<K;i++)
        if (!cache_load((uint32_t)i<<shift)) return 0;
    return 1;
}

static int max_resident(int high,int shift)
{
    int lo=1,hi=high,best=1;

    while (lo<=hi)
    {
        int mid=lo+(hi-lo)/2;
        if (all_hit(mid,shift))
        {
            best=mid;
            lo=mid+1;
        }
        else hi=mid-1;
    }
    return best;
}

static int find_b(void)
{
    int b=0;

    cache_flush();
    cache_load(0);
    while (b<31&&cache_load((uint32_t)1<<b)) b++;
    return b;
}

static int measure_policy(int E,int shift)
{
    int trials=64,hit_count=0,t,k;

    for (t=0;t<trials;t++)
    {
        cache_flush();
        for (k=0;k<E;k++) cache_load((uint32_t)k<<shift);
        cache_load(0);
        for (k=E;k<=2*E-2;k++) cache_load((uint32_t)k<<shift);
        hit_count+=cache_load(0);
    }

    if (hit_count==trials) return POLICY_LRU;
    if (hit_count==0) return POLICY_FIFO;
    return POLICY_RANDOM;
}

void solve(void)
{
    int b,capacity,E,S,s,policy,write_allocate;
    int cand;

    b=find_b();
    capacity=max_resident(MAX_LINES,b);
    E=max_resident(32,b+9);
    if (E<1) E=1;

    S=capacity/E;
    s=0;
    while ((1<<s)<S) s++;
    if (S<=0||(1<<s)!=S||s<1||s>9||E>16||capacity!=(E<<s))
    {
        s=0;
        for (cand=1;cand<=9;cand++)
            if (max_resident(32,b+cand)==E)
            {
                s=cand;
                break;
            }
        if (s==0) s=1;
    }

    cache_flush();
    cache_store(0);
    write_allocate=cache_load(0);

    if (E==1) policy=POLICY_LRU;
    else policy=measure_policy(E,b+9);

    report(b,s,E,policy,write_allocate);
}
