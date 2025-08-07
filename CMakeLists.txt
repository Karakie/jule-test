# CMakeの最小バージョンを指定
cmake_minimum_required(VERSION 3.10)

# プロジェクト名を設定
project(obstacle_extractor)

# C++14標準を使用
set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# PCL (Point Cloud Library) パッケージを検索
# REQUIREDを指定することで、PCLが見つからない場合にエラーで終了する
find_package(PCL 1.12 REQUIRED)

# PCLのインクルードディレクトリとリンクディレクトリを設定
include_directories(${PCL_INCLUDE_DIRS})
link_directories(${PCL_LIBRARY_DIRS})

# PCLのコンパイラ定義を追加
add_definitions(${PCL_DEFINITIONS})

# 実行可能ファイルを作成
# プロジェクト名: obstacle_extractor
# ソースファイル: src/main.cpp
add_executable(obstacle_extractor src/main.cpp)

# 実行可能ファイルに必要なライブラリをリンク
# ${PCL_LIBRARIES} にはPCLのすべてのライブラリが含まれる
target_link_libraries(obstacle_extractor ${PCL_LIBRARIES})
