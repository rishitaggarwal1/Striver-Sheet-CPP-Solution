// All Prime Factors in Sorted Order (GeeksforGeeks, Easy)
// https://www.geeksforgeeks.org/problems/prime-factorization/1
// My accepted solution · 2026-12-15 · runtime 0.01 s

vector<int> sieve(int limit)
{
    vector<int> spf(limit+1,0);
    for(int i=2;i<=limit;i++)
    {
        if(spf[i]!=0)   continue;
        spf[i]=i;
        for(int p=i*i;p<=limit;p+=i)
        {
            if(spf[p]==0)
                spf[p]=i;
        }
    }
    return spf;
}
void printPrimeFactorization(int n) {
    // code here
    vector<int> spf = sieve(n);
    while(n>1)
    {
        int f = spf[n];
        cout<<f<<" ";
        n=n/f;
    }
    return;
}
