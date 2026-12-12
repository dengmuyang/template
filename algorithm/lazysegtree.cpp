struct lazytree{
    int n;
    vector<long long>a,d;
    vector<long long>lazy;
    lazytree(vector<long long>&_a){
        n=_a.size();
        a.assign(n+1,0);
        d.assign(4*n+1,0);
        lazy.assign(4*n+1,0);
        for(int i=1;i<=n;i++){
            a[i]=_a[i-1];
        }
        build(1,n,1);
    }
    lazytree(int _n,long long _a[]){
        n=_n;
        a.assign(n+1,0);
        d.assign(4*n+1,0);
        lazy.assign(4*n+1,0);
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
    void push_down(int s,int t,int p){
        int mid=s+(t-s)/2;
        d[p<<1]+=lazy[p]*(mid-s+1);
        d[p<<1|1]+=lazy[p]*(t-mid);
        lazy[p<<1]+=lazy[p];
        lazy[p<<1|1]+=lazy[p];
        lazy[p]=0;
    }
    void update(int l,int r,long long num,int s,int t,int p){
        if(t<l||s>r)return;
        if(s>=l&&t<=r){
            d[p]+=num*(t-s+1);
            lazy[p]+=num;
            return;
        }
        push_down(s,t,p);
        int mid=s+(t-s)/2;
        update(l,r,num,s,mid,p<<1);
        update(l,r,num,mid+1,t,p<<1|1);
        d[p]=d[p<<1]+d[p<<1|1];
    }
    long long find(int l,int r,int s,int t,int p){
        if(t<l||s>r)return 0;
        if(s>=l&&r>=t){
            return d[p];
        }
        push_down(s,t,p);
		int mid=s+(t-s)/2;
        return find(l,r,s,mid,p<<1)+find(l,r,mid+1,t,p<<1|1);
    }
};