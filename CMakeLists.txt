cmake_minimum_required(VERSION 3.15)
project(closest_pair CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Release)
endif()
if(MSVC)
  add_compile_options(/O2 /utf-8)
  add_definitions(-D_CRT_SECURE_NO_WARNINGS)
else()
  add_compile_options(-O2 -Wall)
endif()

# Moi tep .cpp co main rieng -> moi tep la 1 chuong trinh (target) rieng
function(add_prog name src)
  add_executable(${name} ${src})
  target_include_directories(${name} PRIVATE ${CMAKE_SOURCE_DIR}/src)
endfunction()

# Ban day du (dung voi thu muc tests/, results/)
add_prog(closest      src/main.cpp)
add_prog(gen_tests    src/gen_tests.cpp)
add_prog(test_correct src/test_correct.cpp)
add_prog(bench        src/bench.cpp)
add_prog(plot         src/plot.cpp)

# Cac tep chay doc lap
add_prog(vet_can          standalone/1_vet_can.cpp)
add_prog(chia_de_tri_2    standalone/2_chia_de_tri_nlog2n.cpp)
add_prog(chia_de_tri_3    standalone/3_chia_de_tri_nlogn.cpp)
add_prog(so_sanh          standalone/so_sanh_3_thuat_toan.cpp)
add_prog(chay_do_thoi_gian standalone/chay_do_thoi_gian.cpp)

# Bai luyen tap
add_prog(cses_2194     practice/cses_2194.cpp)
add_prog(spoj_cloppair practice/spoj_cloppair.cpp)
