#!/bin/bash

echo "🌾 농업용 SCADA 시스템 빌드 시작..."

# 색상 정의
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
NC='\033[0m' # No Color

# 오류 발생 시 스크립트 중단
set -e

# 현재 디렉토리 확인
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cd "$SCRIPT_DIR"

echo -e "${BLUE}📦 의존성 패키지 확인 중...${NC}"

# Qt6 설치 확인
if ! command -v qmake6 &> /dev/null && ! command -v qmake &> /dev/null; then
    echo -e "${RED}❌ Qt6가 설치되지 않았습니다.${NC}"
    echo "Ubuntu/Debian에서 설치: sudo apt install qt6-base-dev qt6-base-dev-tools"
    echo "또는 Qt 공식 사이트에서 다운로드: https://www.qt.io/download"
    exit 1
fi

# CMake 설치 확인
if ! command -v cmake &> /dev/null; then
    echo -e "${RED}❌ CMake가 설치되지 않았습니다.${NC}"
    echo "Ubuntu/Debian에서 설치: sudo apt install cmake"
    exit 1
fi

# build 디렉토리 설정
BUILD_DIR="build"
if [ -d "$BUILD_DIR" ]; then
    echo -e "${YELLOW}🗑️  기존 빌드 디렉토리 제거 중...${NC}"
    rm -rf "$BUILD_DIR"
fi

echo -e "${BLUE}📁 빌드 디렉토리 생성 중...${NC}"
mkdir -p "$BUILD_DIR"
cd "$BUILD_DIR"

# Qt6 경로 찾기
QT_PATH=""
if command -v qmake6 &> /dev/null; then
    QT_PATH=$(qmake6 -query QT_INSTALL_PREFIX)
elif command -v qmake &> /dev/null; then
    QT_PATH=$(qmake -query QT_INSTALL_PREFIX)
fi

if [ -n "$QT_PATH" ]; then
    echo -e "${GREEN}✅ Qt 경로 발견: $QT_PATH${NC}"
    export CMAKE_PREFIX_PATH="$QT_PATH:$CMAKE_PREFIX_PATH"
fi

echo -e "${BLUE}🔧 CMake 설정 중...${NC}"

# CMake 설정 (Debug 또는 Release)
BUILD_TYPE="${1:-Debug}"
cmake .. \
    -DCMAKE_BUILD_TYPE="$BUILD_TYPE" \
    -DCMAKE_EXPORT_COMPILE_COMMANDS=ON \
    -DCMAKE_VERBOSE_MAKEFILE=OFF

if [ $? -ne 0 ]; then
    echo -e "${RED}❌ CMake 설정 실패${NC}"
    exit 1
fi

echo -e "${GREEN}✅ CMake 설정 완료${NC}"

echo -e "${BLUE}🔨 컴파일 중...${NC}"

# CPU 코어 수 확인
CORES=$(nproc 2>/dev/null || echo 4)
echo -e "${BLUE}   사용 가능한 CPU 코어: $CORES${NC}"

# 병렬 빌드
cmake --build . --parallel $CORES

if [ $? -ne 0 ]; then
    echo -e "${RED}❌ 컴파일 실패${NC}"
    exit 1
fi

echo -e "${GREEN}✅ 컴파일 완료${NC}"

# 실행 파일 확인
if [ -f "SCADA_Application" ]; then
    echo -e "${GREEN}🎉 빌드 성공! 실행 파일: ./build/SCADA_Application${NC}"
    echo -e "${BLUE}📊 실행 파일 정보:${NC}"
    ls -lh SCADA_Application
    echo -e "${BLUE}🔍 의존성 확인:${NC}"
    ldd SCADA_Application | head -10
else
    echo -e "${RED}❌ 실행 파일을 찾을 수 없습니다.${NC}"
    exit 1
fi

echo -e "${GREEN}🌾 농업용 SCADA 시스템 빌드 완료!${NC}"
echo -e "${YELLOW}💡 실행 방법: cd build && ./SCADA_Application${NC}"

# 빌드 통계
echo -e "${BLUE}📈 빌드 통계:${NC}"
echo "   - 빌드 타입: $BUILD_TYPE"
echo "   - 사용된 코어: $CORES"
echo "   - Qt 버전: $(qmake -query QT_VERSION 2>/dev/null || echo 'Unknown')"
echo "   - 컴파일러: $(cmake --version | head -n1)"

cd ..

# 자동 실행 여부 확인
if [ "$2" = "run" ]; then
    echo -e "${BLUE}🚀 애플리케이션 자동 시작...${NC}"
    cd build
    ./SCADA_Application
fi
