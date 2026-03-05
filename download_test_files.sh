#!/bin/bash
# download_test_files.sh

# Criar diretório para os arquivos de teste
mkdir -p test_files
cd test_files

# Baixar arquivos JPEG de teste
wget https://www.di.ubi.pt/~crocker/lena.jpg
wget https://d1mnxluw9mpf9w.cloudfront.net/media/19023/cherry-blossom-fundao.jpg
wget https://www.di.ubi.pt/~operativos/index_files/image003.jpg

echo "Arquivos de teste baixados com sucesso!"