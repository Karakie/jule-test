#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>

// PCLの基本的なヘッダ
#include <pcl/point_cloud.h>
#include <pcl/point_types.h>

// ファイルI/Oに関するヘッダ
#include <pcl/io/pcd_io.h>
#include <pcl/io/ply_io.h>

// フィルタリングに関するヘッダ
#include <pcl/filters/voxel_grid.h>
#include <pcl/filters/extract_indices.h>

// セグメンテーション（地面分離）に関するヘッダ
#include <pcl/segmentation/progressive_morphological_filter.h>

// 可視化に関するヘッダ
#include <pcl/visualization/pcl_visualizer.h>

// 設定値を保持する構造体
struct Config {
    int max_window_size;
    float slope;
    float initial_distance;
    float max_distance;
    float voxel_leaf_size;
};

// config.txtを読み込む関数
// C++の基本的なファイルストリームを使って実装
Config loadConfig(const std::string& path) {
    Config config;
    std::ifstream config_file(path);
    if (!config_file.is_open()) {
        // ファイルが開けなかった場合はエラーメッセージを表示してデフォルト値を設定
        std::cerr << "Error: Could not open config file: " << path << std::endl;
        std::cerr << "Using default parameters." << std::endl;
        config.max_window_size = 33;
        config.slope = 1.0f;
        config.initial_distance = 0.15f;
        config.max_distance = 3.0f;
        config.voxel_leaf_size = 0.1f;
        return config;
    }

    std::string line;
    std::map<std::string, std::string> params;
    while (std::getline(config_file, line)) {
        // コメント行や空行はスキップ
        if (line.empty() || line[0] == '#') {
            continue;
        }
        // "key = value" の形式をパース
        size_t delimiter_pos = line.find('=');
        if (delimiter_pos != std::string::npos) {
            std::string key = line.substr(0, delimiter_pos);
            std::string value = line.substr(delimiter_pos + 1);
            // keyとvalueの空白をトリム
            key.erase(0, key.find_first_not_of(" \t"));
            key.erase(key.find_last_not_of(" \t") + 1);
            value.erase(0, value.find_first_not_of(" \t"));
            value.erase(value.find_last_not_of(" \t") + 1);
            params[key] = value;
        }
    }

    // パースした値をConfig構造体に格納
    try {
        config.max_window_size = std::stoi(params.at("max_window_size"));
        config.slope = std::stof(params.at("slope"));
        config.initial_distance = std::stof(params.at("initial_distance"));
        config.max_distance = std::stof(params.at("max_distance"));
        config.voxel_leaf_size = std::stof(params.at("voxel_leaf_size"));
    } catch (const std::out_of_range& oor) {
        std::cerr << "Error: A value in config file is out of range. " << oor.what() << std::endl;
        exit(EXIT_FAILURE);
    } catch (const std::invalid_argument& ia) {
        std::cerr << "Error: A value in config file is invalid. " << ia.what() << std::endl;
        exit(EXIT_FAILURE);
    }


    return config;
}


int main(int argc, char** argv) {
    // === 1. コマンドライン引数のチェック ===
    if (argc != 2) {
        std::cerr << "Usage: " << argv[0] << " <file.pcd | file.ply>" << std::endl;
        return -1;
    }

    std::string filepath = argv[1];
    std::string extension = filepath.substr(filepath.find_last_of("."));

    if (extension != ".pcd" && extension != ".ply") {
        std::cerr << "Error: Invalid file format. Only .pcd and .ply files are supported." << std::endl;
        std::cerr << "Usage: " << argv[0] << " <file.pcd | file.ply>" << std::endl;
        return -1;
    }

    // === 2. コンフィグファイルの読み込み ===
    std::cout << "Loading config file..." << std::endl;
    Config config = loadConfig("config/config.txt");
    std::cout << "  - max_window_size: " << config.max_window_size << std::endl;
    std::cout << "  - slope: " << config.slope << std::endl;
    std::cout << "  - initial_distance: " << config.initial_distance << std::endl;
    std::cout << "  - max_distance: " << config.max_distance << std::endl;
    std::cout << "  - voxel_leaf_size: " << config.voxel_leaf_size << std::endl;


    // === 3. 点群ファイルの読み込み ===
    pcl::PointCloud<pcl::PointXYZ>::Ptr cloud(new pcl::PointCloud<pcl::PointXYZ>);
    std::cout << "Loading point cloud file: " << filepath << std::endl;

    if (extension == ".pcd") {
        if (pcl::io::loadPCDFile<pcl::PointXYZ>(filepath, *cloud) == -1) {
            std::cerr << "Error: Could not read PCD file: " << filepath << std::endl;
            return -1;
        }
    } else if (extension == ".ply") {
        if (pcl::io::loadPLYFile<pcl::PointXYZ>(filepath, *cloud) == -1) {
            std::cerr << "Error: Could not read PLY file: " << filepath << std::endl;
            return -1;
        }
    }
    std::cout << "Loaded " << cloud->width * cloud->height << " data points." << std::endl;

    // === 4. 処理前の点群を表示 ===
    std::cout << "Visualizing original point cloud... (Close window to continue)" << std::endl;
    pcl::visualization::PCLVisualizer::Ptr viewer_before(new pcl::visualization::PCLVisualizer("Original Cloud"));
    viewer_before->setBackgroundColor(0, 0, 0);
    viewer_before->addPointCloud<pcl::PointXYZ>(cloud, "original_cloud");
    viewer_before->addCoordinateSystem(1.0);
    viewer_before->spin();


    // === 5. ダウンサンプリング ===
    std::cout << "Downsampling point cloud..." << std::endl;
    pcl::PointCloud<pcl::PointXYZ>::Ptr cloud_filtered(new pcl::PointCloud<pcl::PointXYZ>);
    pcl::VoxelGrid<pcl::PointXYZ> sor;
    sor.setInputCloud(cloud);
    sor.setLeafSize(config.voxel_leaf_size, config.voxel_leaf_size, config.voxel_leaf_size);
    sor.filter(*cloud_filtered);
    std::cout << "Downsampled to " << cloud_filtered->width * cloud_filtered->height << " data points." << std::endl;


    // === 6. 地面分離 (Progressive Morphological Filter) ===
    std::cout << "Segmenting ground plane..." << std::endl;
    pcl::PointIndicesPtr ground_indices(new pcl::PointIndices);
    pcl::ProgressiveMorphologicalFilter<pcl::PointXYZ> pmf;
    pmf.setInputCloud(cloud_filtered);
    pmf.setMaxWindowSize(config.max_window_size);
    pmf.setSlope(config.slope);
    pmf.setInitialDistance(config.initial_distance);
    pmf.setMaxDistance(config.max_distance);
    pmf.extract(ground_indices->indices);


    // === 7. 地面と障害物点群を抽出 ===
    pcl::PointCloud<pcl::PointXYZ>::Ptr ground_cloud(new pcl::PointCloud<pcl::PointXYZ>);
    pcl::PointCloud<pcl::PointXYZ>::Ptr obstacle_cloud(new pcl::PointCloud<pcl::PointXYZ>);

    pcl::ExtractIndices<pcl::PointXYZ> extract;
    extract.setInputCloud(cloud_filtered);
    extract.setIndices(ground_indices);
    // 地面を抽出
    extract.filter(*ground_cloud);

    // 障害物を抽出 (setNegative(true)でインデックス以外を抽出)
    extract.setNegative(true);
    extract.filter(*obstacle_cloud);

    std::cout << "Ground points: " << ground_cloud->size() << std::endl;
    std::cout << "Obstacle points: " << obstacle_cloud->size() << std::endl;


    // === 8. 処理後の点群を色分けして表示 ===
    std::cout << "Visualizing segmented point cloud... (Close window to continue)" << std::endl;
    pcl::visualization::PCLVisualizer::Ptr viewer_after(new pcl::visualization::PCLVisualizer("Segmented Cloud"));
    viewer_after->setBackgroundColor(0, 0, 0);

    // 地面を緑色で表示
    pcl::visualization::PointCloudColorHandlerCustom<pcl::PointXYZ> ground_color(ground_cloud, 0, 255, 0);
    viewer_after->addPointCloud<pcl::PointXYZ>(ground_cloud, ground_color, "ground_cloud");

    // 障害物を赤色で表示
    pcl::visualization::PointCloudColorHandlerCustom<pcl::PointXYZ> obstacle_color(obstacle_cloud, 255, 0, 0);
    viewer_after->addPointCloud<pcl::PointXYZ>(obstacle_cloud, obstacle_color, "obstacle_cloud");

    viewer_after->addCoordinateSystem(1.0);
    viewer_after->spin();


    // === 9. 障害物点群をファイルに出力 ===
    std::cout << "Saving obstacle cloud to filtered_cloud.pcd..." << std::endl;
    pcl::io::savePCDFileASCII("filtered_cloud.pcd", *obstacle_cloud);
    std::cout << "Saved " << obstacle_cloud->size() << " points to filtered_cloud.pcd." << std::endl;

    std::cout << "Processing finished." << std::endl;

    return 0;
}
