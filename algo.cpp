namespace algo{
    constexpr int mod=1e9+7;
    long long qpow(long long a,long long b,long long p=mod){
        long long res=1;
        while(b){
            if(b&1)res=res*a%p;
            a=a*a%p;
            b>>=1;
        }
        return res%p;
    }
    template<class T=int>
    struct bit{
        vector<int>c;
        vector<int>a;
        int len;
        int size(){return len;};
        int&operator[](int&id){return a[id];};
        inline int lowbit(int x){return (x)&(-x);}
        void clear(int n){
            c.resize(n+1);
            a.resize(n+1);
            len=n;
            for(int i=0;i<=n;i++){
                a[i]=c[i]=0;
            }
        }
        void build(int n,T a[]){
            len=n;
            for(int i=1;i<=n;i++){
                c[i]=a[i];
            }
            for(int i=1;i<=n;i++){
                int fa=i+lowbit(i);
                if(fa<=n)c[fa]+=c[i];
            }
        }
        void build(vector<T>&a){
            int len=a.size();
            for(int i=0;i<len;i++){
                c[i+1]=a[i];
            }
            for(int i=1;i<=len;i++){
                int fa=i+lowbit(i);
                if(fa<=len)c[fa]+=c[i];
            }
        }
        void add(int i,int val){
            for(;i<=len;i+=lowbit(i))c[i]+=val;
        }
        void change(int i,T nw){
            add(i,nw-a[i]);
        }
        T query(int i){
            T ans=0;
            for(;i>0;i-=lowbit(i))ans+=c[i];
            return ans;
        }
        T find(int l,int r){
            return query(r)-query(l);
        }
    };
    template<class T,class compare=less<T>>
    struct st{
        int logx[N];
        T f[N][30];
        int n;
        compare cmp=compare();
        void to_log(T _n){
            logx[1]=0;
            for(int i=2;i<=n;i++)logx[i]=logx[(i>>1)]+1;
        }
        void ST(T n){
            to_log(n);
            for(int j=1;(1<<j)<=n;j++){
                for(int i=1;i+(1<<j)-1<=n;i++){
                    int l=f[i][j-1],r=f[i+(1<<(j-1))][j-1];
                    f[i][j]=cmp(l,r)?r:l;
                }
            }
        }
        void build(T _n,T a[]){
            n=_n;
            for(int i=1;i<=n;i++)f[i][0]=a[i];
            ST(n);
        }
        void build(vector<T>a){
            n=a.size();
            for(int i=1;i<=a.size();i++)f[i][0]=a[i-1];
            ST(a.size());
        }
        T find(int l,int r){
            int cnt=0,x=r-l+1;
            cnt=logx[x];
            int left=f[l][cnt],right=f[r-(1<<cnt)+1][cnt];
            return cmp(left,right)?right:left;
        }
    };
    
}
using namespace algo;
