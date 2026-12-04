struct unifind{
    vector<int>fa;
    int n;
    unifind(int _n,int x=0){
        fa.resize(_n+1);
        n=_n;
        for(int i=0;i<=n;i++){
            fa[i]=i+x;
        }
    }
    int find(int x){
        if(fa[x]==x)return x;
        else {
            fa[x]=find(fa[x]);
            return fa[x];
        }
    }
    void merge(int x,int y){
        fa[find(x)]=find(y);
    }
    bool check(int x,int y){
        return find(x)==find(y);
    }
};
