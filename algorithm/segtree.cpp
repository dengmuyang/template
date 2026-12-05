struct segtree{
    int n;
    vector<int>a,d;
    segtree(vector<int>&_a){
        n=_a.size();
        a.assign(n+1,0);
        d.assign(4*n+1,0);
        for(int i=1;i<=n;i++){
            a[i]=_a[i-1];
        }
        build(1,n,1);
    }
    segtree(int _n,int _a[]){
        n=_n;
        a.assign(n+1,0);
        d.assign(4*n+1,0);
        for(int i=1;i<=n;i++){
            a[i]=_a[i];
        }
        build(1,n,1);
    }
    void build(int s,int t,int p){
        if(s==t){
            d[p]=a[t];
            return;
        }
        int mid=s+(t-s)/2;
        build(s,mid,p<<1);
        build(mid+1,t,p<<1|1);
        d[p]=d[p<<1]+d[p<<1|1];
    }
    void update(int id,int num,int s,int t,int p){
        if(t<id||s>id)return;
        if(s==t){
            d[p]+=id;
            return;
        }
        int mid=s+(t-s)/2;
        update(id,num,s,mid,p<<1);
        update(id,num,mid+1,t,p<<1|1);
        d[p]=d[p<<1]+d[p<<1|1];
    }
    int find(int l,int r,int s,int t,int p){
        if(t<l||s>r)return 0;
        if(s>=l&&r>=t){
        	return d[p];
        }
		int mid=s+(t-s)/2;
        return find(l,r,s,mid,p<<1)+find(l,r,mid+1,t,p<<1|1);
    }
};