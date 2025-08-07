# PCL 障害物抽出プログラム

## 概要

このプログラムは、PCD (Point Cloud Data) または PLY 形式の点群ファイルを読み込み、PCL (Point Cloud Library) の `ProgressiveMorphologicalFilter` を使用して地面と障害物を分離するC++アプリケーションです。

主な機能は以下の通りです。
*   PCDまたはPLYファイルの読み込み
*   点群のダウンサンプリングによる処理の高速化
*   `ProgressiveMorphologicalFilter` を用いた地面の検出
*   処理前後の点群をビジュアライザで表示
*   地面（緑）と障害物（赤）を色分けして表示
*   抽出した障害物点群を `filtered_cloud.pcd` としてファイルに保存

## 動作環境

*   OS: Ubuntu 22.04 / 24.04
*   依存ライブラリ: PCL (Point Cloud Library)

## インストール方法

このプロジェクトにはPCLが必要です。以下のスクリプトを実行して、PCLをインストールしてください。

```bash
chmod +x install_pcl.sh
./install_pcl.sh
```

スクリプトは `apt-get` を使用して、開発に必要な `libpcl-dev` パッケージをインストールします。実行には `sudo` 権限が必要です。

## ビルドの方法

このプロジェクトはCMakeを使用してビルドします。

1.  **buildディレクトリの作成と移動**:
    ```bash
    mkdir -p build
    cd build
    ```

2.  **CMakeの実行**:
    プロジェクトのルートディレクトリで以下のコマンドを実行し、ビルドファイルを生成します。
    ```bash
    cmake ..
    ```

3.  **コンパイル**:
    `make` コマンドでソースコードをコンパイルします。
    ```bash
    make
    ```
    成功すると、`build` ディレクトリ内に `obstacle_extractor` という名前の実行可能ファイルが生成されます。

## プログラムの使用方法

`build` ディレクトリから、以下の形式でプログラムを実行します。引数には、処理したいPCDまたはPLYファイルのパスを指定してください。

```bash
./obstacle_extractor ../data/your_point_cloud_file.pcd
```
または
```bash
./obstacle_extractor ../data/your_point_cloud_file.ply
```

プログラムを実行すると、以下の処理が順に行われます。
1.  処理前の点群がウィンドウに表示されます。ウィンドウを閉じると次に進みます。
2.  地面と障害物が分離され、色分けされた点群が新しいウィンドウに表示されます。ウィンドウを閉じるとプログラムが終了します。
3.  プロジェクトのルートディレクトリに、障害物のみを含む `filtered_cloud.pcd` が出力されます。

`data` ディレクトリにテスト用の点群ファイルを入れて使用することを推奨します。

## 設定ファイル

`config/config.txt` ファイルを編集することで、地面分離とダウンサンプリングのパラメータを調整できます。

```txt
# ProgressiveMorphologicalFilter Parameters
max_window_size = 33  # 地面フィルタの最大窓サイズ
slope = 1.0           # 許容される最大傾斜
initial_distance = 0.15 # 地面と見なす初期距離の閾値
max_distance = 3.0    # 地面からの最大許容距離

# Downsampling Parameters
voxel_leaf_size = 0.1 # ダウンサンプリングのボクセルサイズ (m)
```
これらの値を変更することで、異なる環境やデータセットに対して最適な結果を得ることができます。
