#include <iostream>
#include <algorithm>
#include <vector>
#include <map>
#include <iomanip>
#include <fstream>
#include <sstream>
#include <filesystem>

#include <math.h>
#include<lapacke.h>

#include "functions.cpp"

#define __USE_MATH_DEFINES
#define LEFT_BOUNDRY 0
#define RIGHT_BOUNDRY 3*M_PI

#ifndef UNKNOWN_COEFFICIENTS
#define UNKNOWN_COEFFICIENTS 6
#endif

#ifndef DATA_POINTS
#define DATA_POINTS 8
#endif

int main(){
  double matrix_A[DATA_POINTS*UNKNOWN_COEFFICIENTS];
  double matrix_A_copy[DATA_POINTS*UNKNOWN_COEFFICIENTS];
  double matrix_A_reconstructed[DATA_POINTS*UNKNOWN_COEFFICIENTS];

  std::map<double,double> data_points;

  constexpr int k = std::min(DATA_POINTS,UNKNOWN_COEFFICIENTS);
  double s[std::min(DATA_POINTS,UNKNOWN_COEFFICIENTS)];
  double superb[std::min(DATA_POINTS,UNKNOWN_COEFFICIENTS) - 1];
  double u[DATA_POINTS*DATA_POINTS];
  double vt[UNKNOWN_COEFFICIENTS * UNKNOWN_COEFFICIENTS];

  std::filesystem::create_directories("../data");
  std::filesystem::create_directories("../data/coefficients");

  for(int i=0;i<DATA_POINTS;i++){
    double temp_x = LEFT_BOUNDRY + i* RIGHT_BOUNDRY/(DATA_POINTS-1);
    data_points[temp_x] = y_func(temp_x);
  }

  std::ofstream pointsstream((std::ostringstream()<<"../data/points"<<DATA_POINTS<<".csv").str());
  for(const auto [key,value] : data_points){
    std::cout<<std::fixed<<std::setw(9)<<key<<" "<<value<<std::endl;
    pointsstream<<value<<",";
  }

  std::cout<<"--- MATRIX A ---"<<std::endl;
  for(int i=0;i<DATA_POINTS;i++){
    for(int j=0;j<UNKNOWN_COEFFICIENTS;j++){
      double temp_x = LEFT_BOUNDRY + i* RIGHT_BOUNDRY/(DATA_POINTS-1);
      matrix_A[i*UNKNOWN_COEFFICIENTS + j] = std::pow(temp_x,j);
      std::cout<<std::fixed<<std::setw(12)<<std::setprecision(4)<<matrix_A[i*UNKNOWN_COEFFICIENTS + j];
    }
    std::cout<<std::endl;
  }

  std::copy(matrix_A,&(matrix_A[DATA_POINTS*UNKNOWN_COEFFICIENTS]), matrix_A_copy);

  //TASK 6
  lapack_int info = LAPACKE_dgesvd(
      LAPACK_ROW_MAJOR,'A','A',DATA_POINTS,
      UNKNOWN_COEFFICIENTS,matrix_A_copy,UNKNOWN_COEFFICIENTS,
      s,u,DATA_POINTS,
      vt,UNKNOWN_COEFFICIENTS,superb
      );

  if(info){
    std::cout<<"LAPACKE_dgesvd failed with info code: "<<info<<std::endl;
    exit(1);
  }

  // TASK 7
  std::ofstream data_stream((std::stringstream()<<"../data/delta"<<UNKNOWN_COEFFICIENTS<<".txt").str());
  for(int i=0;i<std::min(DATA_POINTS,UNKNOWN_COEFFICIENTS);i++){
    data_stream<<s[i]<<",";
  }

  // TASK 8
  double max_matrix_difference_residual =0;

  std::cout<<"--- RECONSTRUCTED MATRIX A ---"<<std::endl;
  for (int i = 0; i < DATA_POINTS; ++i) {
    for (int j = 0; j < UNKNOWN_COEFFICIENTS; ++j) {
      double sum = 0.0;
      for (int r = 0; r < k; ++r) {
        sum += u[i * DATA_POINTS + r] * s[r] * vt[r * UNKNOWN_COEFFICIENTS + j];
      }
      std::cout<<std::fixed<<std::setw(12)<<sum;
      matrix_A_reconstructed[i * UNKNOWN_COEFFICIENTS + j] = sum;
      double matrix_difference_residual = std::abs(matrix_A[i*UNKNOWN_COEFFICIENTS + j] 
        - matrix_A_reconstructed[i * UNKNOWN_COEFFICIENTS + j]);
      max_matrix_difference_residual = max_matrix_difference_residual<matrix_difference_residual 
        ? matrix_difference_residual : max_matrix_difference_residual;
    }
    std::cout<<std::endl;
  }  

  // TASK 9
  double coeffs[UNKNOWN_COEFFICIENTS] = {0.0};
  for (int r = 0; r < k; ++r) {
    double proj = 0.0;
    int i = 0;
    for (const auto& [x, y] : data_points) {
      proj += u[i++ * DATA_POINTS + r] * y;
    }
    for (int j = 0; j < UNKNOWN_COEFFICIENTS; ++j) {
      coeffs[j] += vt[r * UNKNOWN_COEFFICIENTS + j] * (proj / s[r]);
    }
  }

  std::ofstream coeffs_stream((std::ostringstream()<<"../data/coefficients/coefficients"<<UNKNOWN_COEFFICIENTS<<".txt").str());
  for (int j = 0; j < UNKNOWN_COEFFICIENTS; ++j) {
    coeffs_stream << std::setprecision(15) << coeffs[j] << ",";
  }

  // COMPUTE AND SAVE RMS ERROR
  double rms_sum = 0.0;
  int idx = 0;
  for (const auto& [x, y] : data_points) {
    double fitted = 0.0;
    for (int j = 0; j < UNKNOWN_COEFFICIENTS; ++j) {
      fitted += coeffs[j] * std::pow(x, j);
    }
    rms_sum += (fitted - y) * (fitted - y);
  }
  std::ofstream rms_stream((std::ostringstream()<<"../data/RMS"<<UNKNOWN_COEFFICIENTS<<".csv").str());
  rms_stream << std::sqrt(rms_sum / DATA_POINTS);

  // ACCURACY CHECKING
  std::cout<<std::scientific<<"Largest difference between original and reconstructed matrix: "<<max_matrix_difference_residual<<std::endl;

  return 0;
}
