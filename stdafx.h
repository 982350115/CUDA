#pragma once

#include <Windows.h>
#include <stdio.h>
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <queue>
#include <map>
#include <mutex>
#include <random>
#include <bitset>
#include <memory>
#include <sstream>
#include <algorithm>
#include <functional>
#include "defines_qt.h"
#include "defines_vtk.h"
#include "defines_typedef.h"
#include "singleton.h"

const double PI = 3.1415926;
const double ERR_ACCURATE = 0.01; // 光线跟踪算法的精度
const double MAX_DOUBLE = std::numeric_limits<double>::max();
const double MIN_DOUBLE = std::numeric_limits<double>::min();

typedef std::array<std::size_t, 3> Facet; // Triple of indices

#pragma execution_character_set("utf-8")

#include "defines_cgal.h"