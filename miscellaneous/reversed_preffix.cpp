int main(){
	int n,m; cin>>n>>m;
	vi arr(n+2);
	vi PrefDer(n+1);
	vi PrefIzq(n+1);
	vi izq(n+1);
	izq[0]=0;
	arr[0]=0;
	arr[n+2]=0;
	PrefDer[0]=0;
	PrefIzq[0]=0;
	lli aux=0;
	fore(i,1,n+1){
    	cin>>aux;
    	arr[i]=aux;
    	if(aux<arr[i-1]){
            PrefDer[i]=PrefDer[i-1]+(arr[i-1]-aux);
    	}
    	else{
            PrefDer[i]=PrefDer[i-1];
    	}
 
	}
	fore(i,1,n+2){
    	if(arr[(n+2)-(i+1)]<arr[(n+2)-i] and arr[(n+2)-(i+1)]!=0){
            PrefIzq[i]=PrefIzq[i-1]+(arr[(n+2)-i]-arr[(n+2)-(i+1)]);
        	//cout<<arr[(n+2)-i]<<" esto es i "<<i<<ENDL;
    	}
    	else{
            PrefIzq[i]=PrefIzq[i-1];
        	//cout<<i<<"  equisde"<<ENDL;
    	}
 
	}

	fore(i,1,n+1){
    	izq[i]=PrefIzq[(n+1)-i];
	}
	int l,r;
	fore(i,0,m){
    	cin>>l>>r;
    	if(l<r){
            cout<<PrefDer[r]-PrefDer[l]<<ENDL;
    	}
    	else{
            cout<<abs(izq[r]-izq[l])<<ENDL;
    	}
	}
	fore(i,1,n+1){
    	cout<<arr[i]<<"  "<<PrefDer[i]<<" "<<izq[i]<<ENDL;
	}
}
