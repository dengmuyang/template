const long long base=1000000LL;
const int width=6;
struct bigint{
    int f=1;
    vector<long long>num;
    bigint():f(1),num(1,0){}
    bigint(int n):num(n,0){}
    bigint(int _f,vector<long long>_v):f(_f),num(_v){}
    bigint(long long x){
        f=(x<0)?-1:1;
        x=abs(x);
        num.clear();
        do{
            num.push_back(x%base);
            x/=base;
        }while(x>0);
    }
    int size()const{
        return (int)num.size();
    }
    void rlz(){
        while(num.size()>1&&num.back()==0)num.pop_back();
        if(num.size()==1&&num[0]==0)f=1;
    }
    long long& operator[](int x){return num[x];}
    long long operator[](int x)const{
        return num[x];
    }
    bool operator==(const bigint&b)const{
        return f==b.f&&num==b.num;
    }
    bool operator<(const bigint&b)const{
        if((int)num.size()!=b.size())return (int)num.size()<b.size();
        for (int i=size()-1;i>=0;i--)
            if(num[i]!=b[i])return num[i]<b[i];
        return false;
    }
    bool operator<=(const bigint&b)const{
        return ((*this)<b)||((*this)==b);
    }
    bigint operator+(const bigint&b)const{
        if(b.size()>size())return b+(*this);
        vector<long long>c;
        long long t=0;
        for(int i=0;i<size();i++){
            t+=num[i]+(i<b.size()?b.num[i]:0);
            c.push_back(t%base);
            t/=base;
        }
        if(t)c.push_back(t);
        return bigint(1,c);
    }
    bigint operator-(const bigint&b)const{
        bigint a=(*this);
        bigint ans;
        if(a<b){
            bigint t=b-a;
            t.f=-1;
            return t;
        }
        vector<long long>c=num;
        for(int i=0;i<b.size();i++){
            c[i]-=b.num[i];
            if(c[i]<0){
                c[i]+=base;
                c[i+1]--;
            }
        }
        bigint res(1,c);
        res.rlz();
        return res;
    }
    bigint operator/(long long x)const{
        if(x==0)return bigint(1,{0});
        if(x<0){
            bigint res=(*this)/(-x);
            res.f*=-1;
            return res;
        }
        bigint res(*this);
        long long t=0;
        for(int i=res.size()-1;i>=0;i--){
            t=t*base+res[i];
            res[i]=t/x;
            t%=x;
        }
        res.rlz();
        if(res.size()==1&&res[0]==0)res.f=1;
        else res.f=f;
        return res;
    }
    bigint operator*(const bigint&b)const{
        bigint a=(*this);
        int n=a.size(),m=b.size();
        bigint ans(n+m+1);
        for(int i=0;i<n;i++){
            for(int j=0;j<m;j++){
                int id=i+j;
                ans[id]+=a[i]*b[j];
            }
        }
        long long t = 0;
        for (int i=0;i<(int)ans.size();i++){
            ans.num[i]+=t;
            t=ans.num[i]/base;
            ans.num[i]%=base;
        }
        ans.rlz();
        return ans;
    }
    pair<bigint,bigint> divide(bigint&b)const{
        if(b.size()==1&&b[0]==0)throw runtime_error("Can not be zero");
        int ans_f=f*b.f;
        bigint a_abs=*this;
        a_abs.f=1;
        bigint b_abs=b;
        b_abs.f=1;
        if(a_abs<b_abs){
            return {a_abs,bigint(1,{0})};
        }
        bigint ans((int)a_abs.size());
        ans.f=ans_f;
        bigint t;
        t.f=1;
        for(int i=a_abs.size()-1;i>=0;i--){
            long long l=-1,r=base;
            t.num.insert(t.num.begin(),a_abs[i]);
            t.rlz();
            while(l+1<r){
                long long mid=l+(r-l)/2;
                bigint tmp=b_abs*bigint(1,{mid});
                if(tmp<=t){
                    l=mid;
                }
                else r=mid;
            }
            ans[i]=l;
            t=t-b_abs*bigint(1,{ans[i]});
        }
        ans.rlz();
        return {t,ans};
    }
    bigint operator/(bigint&b)const{
        return divide(b).second;
    }
    bigint operator%(bigint&b)const{
        return divide(b).first;
    }
    bigint operator+=(bigint&b){
        return (*this)+b;
    }
    bigint operator*=(bigint&b){
        return (*this)*b;
    }
    bigint operator/=(bigint&b){
        return (*this)/b;
    }
    bigint operator-=(bigint&b){
        return (*this)-b;
    }
    bigint operator%=(bigint&b){
        return (*this)%b;
    }
    friend istream&operator>>(istream&in,bigint&t){
        string s;
        if(!(in>>s))return in;
        int end=(s[0]=='-'?1:0);
        t.f=(s[0]=='-'?-1:1);
        t.num.clear();
        for(int i=s.size()-1;i>=end;i-=width){
            int len=min(width,i-end+1);
            string xx=s.substr(i-len+1,len);
            t.num.push_back(stoll(xx));
        }
        return in;
    }
    friend ostream&operator<<(ostream&os,bigint t){
        t.rlz();
        if (t.f==-1&&(t.size()>1||t.num[0]>0))os<<'-';
        os<<t.num.back();
        for(int i=t.size()-2;i>=0;i--) {
            os<<setfill('0')<<setw(width)<<t.num[i];
        }
        return os;
    }
};