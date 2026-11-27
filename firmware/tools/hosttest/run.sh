#!/bin/sh
# 판정·점수 로직 PC 시뮬레이션: 실제 breath.h 를 그대로 컴파일해 합성 호흡파형으로 실행
cd "$(dirname "$0")"
sed -e 's/#pragma once//' ../../breath_trainer/breath.h > breath_body.h
g++ -std=c++17 -O1 -include stubs.h test.cpp -o hosttest && ./hosttest
