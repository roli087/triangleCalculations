#include<iostream>
#include<cmath>
using namespace std;

struct Pont{
    int x=0, y=0;
};
struct Haromszog{
    Pont A,B,C;
    int ervenyes=0;
    double terulet=0, kerulet=0;
    double bc=0, ab=0, ac=0;

    double hosszusag(Pont P, Pont Q){
        return sqrt(pow(P.x - Q.x, 2) + pow(P.y - Q.y, 2));
    }

    int det(){
        return A.x*(B.y-C.y)+B.x*(C.y-A.y)+C.x*(A.y-B.y);
    }

    void ervenyesEllenorzes(){
        if(det()==0)
            ervenyes=0;
        else
            ervenyes=1;
    }

    void szamol(){
        bc=hosszusag(B, C);
        ac=hosszusag(A, C);
        ab=hosszusag(A, B);

        terulet=abs(det())/2.0;
        kerulet=bc+ab+ac;
    }
    
};

int main(){
    int n;
    int derekszog=0;
    int maxTerulet=0;
    cin>>n;

    Haromszog h[n];

    for(int i=0; i<n; i++){
        cout<<"Add meg a "<<i+1<<". haromszog A B C koord (x y): "; cin>>h[i].A.x>>h[i].A.y>>h[i].B.x>>h[i].B.y>>h[i].C.x>>h[i].C.y;
    }


    for(int i=0; i<n; i++){
        h[i].ervenyesEllenorzes();
        if(h[i].ervenyes==1){
            h[i].szamol();
            cout<<i+1<<". Haromszog ervenyes."<<endl<<"Terulet: "<<h[i].terulet<<" Kerulet: "<<h[i].kerulet<<endl;

            if(pow(h[i].bc, 2)==pow(h[i].ab, 2)+pow(h[i].ac, 2) || pow(h[i].ab, 2)==pow(h[i].bc, 2)+pow(h[i].ac, 2) || pow(h[i].ac, 2)==pow(h[i].ab, 2)+pow(h[i].bc, 2))
                derekszog++;

            if(h[maxTerulet].terulet<h[i].terulet)
                maxTerulet=i;
        }else
            cout<<i+1<<". Haromszog nem ervenyes"<<endl;
    }

    cout<<endl<<derekszog<<" Derekszogu haromszog van"<<endl;
    cout<<"A legnagyobb terulettel a "<<maxTerulet+1<<". haromszog rendelkezik"<<endl;

    for(int i=0; i<n-1; i++){
        for(int j=0; j<n-1-i; j++){
            if(h[j].ervenyes==1){
                if(h[j].terulet<h[j+1].terulet){
                    Haromszog temp=h[j+1];
                    h[j+1]=h[j];
                    h[j]=temp;
                }else if(h[j].terulet==h[j+1].terulet && h[j].kerulet>h[j+1].kerulet){
                    Haromszog temp=h[j];
                    h[j]=h[j+1];
                    h[j+1]=temp;
                }
            }
        }
    }
    cout<<endl<<"Terulet szerinti csokkeno rendezes:"<<endl;
    for(int i=0; i<n; i++){
        if(h[i].ervenyes==1){
            cout<<"Terulet: "<<h[i].terulet<<" Kerulet: "<<h[i].kerulet<<endl;
        }
    }

    return 0;
}