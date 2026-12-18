#pragma once
#include<vector>
#include<stdexcept>
#include<math.h>

template <int N>
struct vec{
    std::vector<float> numbers=std::vector<float>(N);
    vec(){};
    vec(std::vector<float> numbers){
        if(numbers.size()!=N){
            throw std::invalid_argument("length of vector different than provided length");
        }
        this->numbers=numbers;
    }
    float& operator[](int i);
    vec<N> operator+(vec<N>);
    vec<N> operator-(vec<N>);
    vec<N> operator*(vec<N>);
    vec<N> operator/(vec<N>);
    float dotProduct(vec<N>);
    vec<3> vectorProduct(vec<3>);
    vec<N> operator+(float);
    vec<N> operator-(float);
    vec<N> operator*(float);
    vec<N> operator/(float);
    float distance(vec<N>);
    float modulus();
};

typedef vec<2> vec2;
typedef vec<3> vec3;
typedef vec<4> vec4;

template<int N>
std::ostream& operator<<(std::ostream& out, vec<N>& v) {
    for (int i=0; i<N; i++) out << v[i] << " ";
    return out;
}

template<int N,int M>
struct mat{
    std::vector<vec<M>> numbers=std::vector<vec<M>>(N);
    mat(){};
    mat(std::vector<std::vector<float>> numbers){
        if(numbers.size()!=N){
            throw std::invalid_argument("length of matrix different than provided length");
        }
        for(int i=0;i<N;i++){
            if(numbers[i].size()!=M){
                throw std::invalid_argument("length of matrix different than provided length");
            }
        }
        for(int i=0;i<N;i++){
            for(int j=0;j<M;j++){
                this->numbers[i][j]=numbers[i][j];
            }
        }
    }
    mat(std::vector<vec<M>> numbers){
        if(numbers.size()!=N){
            throw std::invalid_argument("length of matrix different than provided length");
        }
        this->numbers=numbers;
    }
    vec<M>& operator[](int i);
    mat<N,M> operator+(mat<N,M>);
    mat<N,M> operator-(mat<N,M>);
    template<int K>
    mat<N,K> operator*(mat<M,K>);
    vec<N> operator*(vec<M>);
    mat<N,M> operator+(float);
    mat<N,M> operator-(float);
    mat<N,M> operator*(float);
    mat<N,M> operator/(float);
    mat<N,M> elementWiseMultiplication(mat<N,M>);
    float determinant();
    mat<N,M> cofactor();
    mat<M,N> transpose();
    mat<N,M> inverse();
    // mat<M,N+1> mat<M,N>::addColumn(vec<M> col);
};

template<int N>
float& vec<N>::operator[](int i){
    return this->numbers[i];
}

template<int N>
vec<N> vec<N>::operator+(vec<N> other){
    std::vector<float> otherVector=other.numbers;
    std::vector<float> ans(N,0);
    for(int i=0;i<N;i++){
        ans[i]=this->numbers[i]+otherVector[i];
    }
    return vec<N>(ans);
}

template<int N>
vec<N> vec<N>::operator+(float num){
    vec<N> ans;
    for(int i=0;i<N;i++){
        ans[i]=this->numbers[i]+num;
    }
    return ans;
}

template<int N>
vec<N> vec<N>::operator-(vec<N> other){
    std::vector<float> otherVector=other.numbers;
    std::vector<float> ans(N,0);
    for(int i=0;i<N;i++){
        ans[i]=this->numbers[i]-otherVector[i];
    }
    return vec(ans);
}

template<int N>
vec<N> vec<N>::operator-(float num){
    vec<N> ans;
    for(int i=0;i<N;i++){
        ans[i]=this->numbers[i]-num;
    }
    return ans;
}

template<int N>
vec<N> vec<N>::operator*(vec<N> other){
    std::vector<float> otherVector=other.numbers;
    std::vector<float> ans(N,0);
    for(int i=0;i<N;i++){
        ans[i]=this->numbers[i]*otherVector[i];
    }
    return vec<N>(ans);
}

template<int N>
vec<N> vec<N>::operator*(float num){
    vec<N> ans;
    for(int i=0;i<N;i++){
        ans[i]=this->numbers[i]*num;
    }
    return ans;
}

template<int N>
vec<N> vec<N>::operator/(vec<N> other){
    std::vector<float> otherVector=other.numbers;
    std::vector<float> ans(N,0);
    for(int i=0;i<N;i++){
        if(otherVector[i]==0) throw std::invalid_argument("vectors:divison by zero");
        ans[i]=this->numbers[i]/otherVector[i];
    }
    return vec<N>(ans);
}

template<int N>
vec<N> vec<N>::operator/(float num){
    if(num==0){
        throw std::invalid_argument("division by zero not permitted");
    }
    vec<N> ans;
    for(int i=0;i<N;i++){
        ans[i]=this->numbers[i]/num;
    }
    return ans;
}

template<int N>
float vec<N>::dotProduct(vec<N> other){
    float ans=0;
    for(int i=0;i<N;i++){
        ans+=(this->numbers[i]*other.numbers[i]);
    }
    return ans;
}

template<int N>
float vec<N>::distance(vec<N> otherVector){
    float ans=0;
    for(int i=0;i<N;i++){
        ans+=(this->numbers[i]-otherVector.numbers[i])*(this->numbers[i]-otherVector.numbers[i]);
    }
    return sqrt(ans);
}

template<>
inline vec<3> vec<3>::vectorProduct(vec<3> otherVec){
    float x1=this->numbers[0];
    float y1=this->numbers[1];
    float z1=this->numbers[2];
    float x2=otherVec[0];
    float y2=otherVec[1];
    float z2=otherVec[2];
    return vec<3>({y1*z2-z1*y2,z1*x2-x1*z2,x1*y2-y1*x2});
}

template<int N>
float vec<N>::modulus(){
    float ans=0;
    for(int i=0;i<N;i++){
        ans+=(this->numbers[i]*this->numbers[i]);
    }
    return sqrt(ans);
}

template<int N,int M>
vec<M>& mat<N,M>::operator[](int i){
    return this->numbers[i];
}

template<int N,int M>
mat<N,M> mat<N,M>::operator+(mat<N,M> otherMatrix){
    mat<N,M> ans;
    for(int i=0;i<N;i++){
        ans[i]=this->numbers[i]+otherMatrix[i];
    }
    return ans;
}

template<int N,int M>
mat<N,M> mat<N,M>::operator+(float num){
    mat<N,M> ans;
        for(int i=0;i<N;i++){
            ans[i]=this->numbers[i]+num;
        }
    return ans;
}

template<int N,int M>
mat<N,M> mat<N,M>::operator-(mat<N,M> otherMatrix){
    mat<N,M> ans;
    for(int i=0;i<N;i++){
        ans[i]=this->numbers[i]-otherMatrix[i];
    }
    return ans;
}

template<int N,int M>
mat<N,M> mat<N,M>::operator-(float num){
    mat<N,M> ans;
        for(int i=0;i<N;i++){
            ans[i]=this->numbers[i]-num;
        }
    return ans;
}

template<int N,int M>
template<int K>
mat<N,K> mat<N,M>::operator*(mat<M,K> otherMatrix){
    mat<N,K> ans;
    for(int i=0;i<N;i++){
        for(int j=0;j<K;j++){
            for(int m=0;m<M;m++){
                ans[i][j]+=(this->numbers[i][m]*otherMatrix[m][j]);
            }
        }
    }
    return ans;
}
template<int N,int M>
vec<N> mat<N,M>::operator*(vec<M> otherVec){
    vec<N> ans;
    for(int i=0;i<N;i++){
        for(int j=0;j<M;j++){
            ans[i]+=(this->numbers[i][j]*otherVec[j]);
        }
    }
    return ans;
}

template<int N,int M>
mat<N,M> mat<N,M>::operator*(float num){
    mat<N,M> ans;
        for(int i=0;i<N;i++){
            ans[i]=this->numbers[i]*num;
        }
    return ans;
}

template<int N,int M>
mat<N,M> mat<N,M>::operator/(float num){
    if(num==0){
        throw std::invalid_argument("division by zero not permitted");
    }
    mat<N,M> ans;
        for(int i=0;i<N;i++){
            ans[i]=this->numbers[i]/num;
        }
    return ans;
}

template<int N,int M>
mat<N,M> mat<N,M>::elementWiseMultiplication(mat<N,M> otherMatrix){
    mat<N,M> ans;
    for(int i=0;i<N;i++){
        for(int j=0;j<M;j++){
            ans[i][j]=this->numbers[i][j]*otherMatrix[i][j];
        }
    }
    return ans;
}

template<int N,int M>
float mat<N,M>::determinant(){
    if constexpr(N!=M){
        throw std::invalid_argument("determinant of non square matrix not possible");
    }
    else if constexpr (N==1) return this->numbers[0][0];
    else{
        float finalAns=0;
        for(int i=0;i<M;i++){
            mat<N-1,M-1> subMatrix;
            int i2=0,j2=0;
            for(int j=1;j<N;j++){
                j2=0;
                for(int i1=0;i1<M;i1++){
                    if(i1==i) continue;
                    subMatrix[i2][j2]=this->numbers[j][i1];
                    j2++;
                }
                i2++;
            }
            float subDeterminant=subMatrix.determinant();
            if(i%2==0) finalAns+=(this->numbers[0][i]*subDeterminant);
            else finalAns-=(this->numbers[0][i]*subDeterminant);
        }
        return finalAns;
    }
}

template<int N,int M>
mat<N,M> mat<N,M>::cofactor(){
    if constexpr(N!=M){
        throw std::invalid_argument("cofactor of non square matrix not possible");
    } 
    else if constexpr(N==1){
        mat<1,1> ans;
        ans[0][0]=1;
        return ans;
    }
    else{
        mat<N,M> ans;
        for(int i=0;i<N;i++){
            for(int j=0;j<M;j++){
                mat<N-1,M-1> subMatrix;
                int i1=0,j1=0;
                for(int i2=0;i2<N;i2++){
                    if(i2==i) continue;
                    j1=0;
                    for(int j2=0;j2<M;j2++){
                        if(j2==j) continue;
                        subMatrix[i1][j1]=this->numbers[i2][j2];
                        j1++;
                    }
                    i1++;
                }
                float subDeterminant=subMatrix.determinant();
                if((i+j)%2==0) ans[i][j]=subDeterminant;
                else ans[i][j]=-subDeterminant;
            }
        }
        return ans;
    }
}

template<int N,int M>
mat<M,N> mat<N,M>::transpose(){
    mat<M,N> ans;
    for(int i=0;i<N;i++){
        for(int j=0;j<M;j++){
            ans[j][i]=this->numbers[i][j];
        }
    }
    return ans;
}

template<int N,int M>
mat<N,M> mat<N,M>::inverse(){
    if constexpr(N!=M){
        throw std::invalid_argument("inverse of non square matrix not possible");
    }
    else return this->cofactor().transpose()/this->determinant();
}