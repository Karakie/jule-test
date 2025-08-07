#!/bin/bash

# PCL (Point Cloud Library) をUbuntuにインストールするスクリプト

echo "パッケージリストを更新しています..."
sudo apt-get update -y

echo "PCL (libpcl-dev) をインストールしています..."
sudo apt-get install -y libpcl-dev

echo "インストールが完了しました。"
