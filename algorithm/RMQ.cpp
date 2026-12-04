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
