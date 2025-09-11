/*Statement: dado arreglo a[0..n−1], busca subconjunto con suma = target.
Complejidad: O(2^{n/2}).*/
bool meet_in_middle(vector<int>& a,int target){
    int n=a.size(),n1=n/2,n2=n-n1;
    vector<int> A,B;
    for(int m=0;m<(1<<n1);m++){
        int s=0; for(int i=0;i<n1;i++) if(m>>i&1) s+=a[i];
        A.push_back(s);
    }
    for(int m=0;m<(1<<n2);m++){
        int s=0; for(int i=0;i<n2;i++) if(m>>i&1) s+=a[n1+i];
        B.push_back(s);
    }
    sort(B.begin(),B.end());
    for(int x:A){
        if(binary_search(B.begin(),B.end(),target-x)) return true;
    }
    return false;
}

vector<int> a={3,34,4,12,5,2};
int target=9;
cout<<(meet_in_middle(a,target)?"YES":"NO")<<"\n"; // YES (4+5)
