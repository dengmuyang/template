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