// E05: SVD least-squares solution for three teaching points.
#include <lapacke.h>
#include <algorithm>
#include <cmath>
#include <iomanip>
#include <limits>
#include <iostream>
#include <vector>
int main() {
    constexpr lapack_int m=3,n=2;
    const std::vector<double> x{0.,1.,2.}, y{1.,2.,2.};
    std::vector<double> a{1.,0., 1.,1., 1.,2.},s(n),u(m*n),vt(n*n);
    std::vector<double> superb(std::max(1,int(n)-1));
    const lapack_int info=LAPACKE_dgesvd(LAPACK_ROW_MAJOR,'S','S',
        m,n,a.data(),n,s.data(),u.data(),n,vt.data(),n,superb.data());
    if(info!=0) { std::cerr<<"SVD failed: info="<<info<<'\n';return 2; }
    std::vector<double> c(n,0.);
    const double cutoff=std::max(m,n)*std::numeric_limits<double>::epsilon()*s[0];
    for(int k=0;k<n;++k) {
        if(s[k]<=cutoff) continue; // numerical pseudoinverse convention
        double projection=0.;
        for(int i=0;i<m;++i) projection+=u[i*n+k]*y[i];
        for(int j=0;j<n;++j) c[j]+=vt[k*n+j]*(projection/s[k]);
    }
    double sse=0.,normal0=0.,normal1=0.;
    std::cout<<std::fixed<<std::setprecision(12);
    std::cout<<"E05 | c0="<<c[0]<<" (7/6), c1="<<c[1]<<" (1/2)\n";
    for(int i=0;i<m;++i){const double r=c[0]+c[1]*x[i]-y[i];sse+=r*r;normal0+=r;normal1+=x[i]*r;}
    std::cout<<"SSE="<<sse<<" (1/6); A^T r=("<<normal0<<","<<normal1<<")\n";
    if(std::abs(c[0]-7./6.)>1e-12||std::abs(c[1]-0.5)>1e-12||std::abs(sse-1./6.)>1e-12) return 1;
}
