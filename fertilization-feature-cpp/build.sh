#!/bin/bash

# NEVONEX Fertilization Feature - Build Script

set -e  # Exit on error

echo "╔═══════════════════════════════════════════════════════════╗"
echo "║   NEVONEX Fertilization Feature - Build Script           ║"
echo "╚═══════════════════════════════════════════════════════════╝"
echo ""

# Colors
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
NC='\033[0m' # No Color

# Check if CMake is installed
if ! command -v cmake &> /dev/null; then
    echo -e "${RED}Error: CMake not found${NC}"
    echo "Please install CMake 3.15 or later"
    exit 1
fi

# Create build directory
echo -e "${YELLOW}Creating build directory...${NC}"
mkdir -p build
cd build

# Configure with CMake
echo -e "${YELLOW}Configuring project with CMake...${NC}"
cmake ..

# Build
echo -e "${YELLOW}Building project...${NC}"
make -j$(nproc 2>/dev/null || sysctl -n hw.ncpu 2>/dev/null || echo 4)

# Check if build succeeded
if [ -f "fertilization_feature" ]; then
    echo ""
    echo -e "${GREEN}✓ Build successful!${NC}"
    echo ""
    echo "To run the application:"
    echo "  cd build"
    echo "  ./fertilization_feature"
    echo ""
    echo "Output will be generated in: output/"
    echo "Logs will be written to: fertilization.log"
else
    echo -e "${RED}✗ Build failed${NC}"
    exit 1
fi
