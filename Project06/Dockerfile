FROM fedora:latest
RUN dnf update -y && dnf upgrade -y
RUN dnf install -y gcc g++ cmake make
RUN dnf install -y lapack lapack-devel openblas openblas-devel

RUN mkdir -p proj proj/build proj/src
