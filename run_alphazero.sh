#!/bin/bash
#PBS -P gch51701
#PBS -q rt_HF
#PBS -l select=1:ncpus=192:ngpus=1
#PBS -l walltime=12:00:00
#PBS -N chess_az_h200
#PBS -j oe

# 環境設定（ABCIのモジュール環境に合わせる）
module load cuda/12.1  # H200には新しいCUDAが必要
module load cudnn/8.9
module load python/3.11

# 仮想環境のアクティベート
source ~/envs/alphazero/bin/activate

# 作業ディレクトリへ移動
cd $PBS_O_WORKDIR

# 実行
# シングルGPUでSelf-PlayとTrainingを並行して回すため、
# マルチプロセッシングを使用するスクリプトを叩く
python main.py \
    --num_workers 16 \
    --batch_size 2048 \
    --num_simulations 800 \
    --device cuda