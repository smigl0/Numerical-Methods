CXX ?= g++
CPPFLAGS ?=
CXXFLAGS ?= -O2 -std=c++17 -Wall -Wextra -pedantic
LAPACK_LIBS ?= -llapacke -llapack -lblas
BIN_DIR := bin
CORE := 01_polynomial_design_matrix 02_least_squares_residuals 03_svd_reconstruction_2x2 04_lapacke_thin_svd 05_svd_linear_fit_toy
OPTIONAL := 06_optional_small_singular_values
CORE_BINS := $(addprefix $(BIN_DIR)/,$(CORE))
.PHONY: all optional check clean
all: $(CORE_BINS)
optional: $(BIN_DIR)/$(OPTIONAL)
$(BIN_DIR):
	mkdir -p $(BIN_DIR)
$(BIN_DIR)/01_polynomial_design_matrix $(BIN_DIR)/02_least_squares_residuals $(BIN_DIR)/03_svd_reconstruction_2x2: $(BIN_DIR)/%: examples/%.cpp | $(BIN_DIR)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $< -o $@
$(BIN_DIR)/04_lapacke_thin_svd $(BIN_DIR)/05_svd_linear_fit_toy $(BIN_DIR)/06_optional_small_singular_values: $(BIN_DIR)/%: examples/%.cpp | $(BIN_DIR)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $< -o $@ $(LAPACK_LIBS)
check: all
	@set -e; for exe in $(CORE_BINS); do echo "=== $$exe ==="; ./$$exe; done
clean:
	rm -rf $(BIN_DIR)
