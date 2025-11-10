#include <iostream>
#include <initializer_list>
using namespace std;

template<typename T, size_t N, size_t M>
class Matrice {
    T data[N][M]{};
public:
    Matrice() { for(size_t i=0;i<N;i++) for(size_t j=0;j<M;j++) data[i][j]=0; }
    Matrice(initializer_list<initializer_list<T>> init){
        size_t i=0;
        for(auto& row : init){
            size_t j=0;
            for(auto& val : row) data[i][j++]=val;
            i++;
        }
    }
    Matrice<T,N,M> operator+(const Matrice<T,N,M>& other) const {
        Matrice<T,N,M> res;
        for(size_t i=0;i<N;i++) for(size_t j=0;j<M;j++) res.data[i][j]=data[i][j]+other.data[i][j];
        return res;
    }
    template<size_t P>
    Matrice<T,N,P> operator*(const Matrice<T,M,P>& other) const {
        Matrice<T,N,P> res;
        for(size_t i=0;i<N;i++)
            for(size_t j=0;j<P;j++)
                for(size_t k=0;k<M;k++)
                    res.data[i][j]+=data[i][k]*other.data[k][j];
        return res;
    }
    friend ostream& operator<<(ostream& os, const Matrice& m){
        for(size_t i=0;i<N;i++){
            for(size_t j=0;j<M;j++) os << m.data[i][j] << " ";
            os << endl;
        }
        return os;
    }
};

int main(){
    Matrice<int,2,2> m1{{1,2},{3,4}};
    Matrice<int,2,2> m2{{5,6},{7,8}};
    cout << m1+m2;
    Matrice<int,2,3> m3{{1,2,3},{4,5,6}};
    Matrice<int,3,2> m4{{1,2},{3,4},{5,6}};
    cout << m3*m4;
}
