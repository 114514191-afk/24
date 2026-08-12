#!/bin/bash
set -e

# 需要打包的文件列表（按顺序）
FILES=("temp.pak" "24")
OUTPUT="24setup"

echo "🔨 编译安装程序..."
g++ -std=c++17 24setup.cpp -o $OUTPUT

echo "📦 嵌入资源文件..."
# 创建临时目录
mkdir -p tmp_pack
PAYLOAD_FILE="tmp_pack/payload.bin"

# 清空 payload 文件
> "$PAYLOAD_FILE"

# 遍历文件，写入长度头+数据
for f in "${FILES[@]}"; do
    if [ ! -f "$f" ]; then
        echo "错误：文件 $f 不存在"
        exit 1
    fi
    # 获取文件大小
    size=$(stat -f%z "$f")
    # 写入4字节小端长度
    perl -e "print pack('V', $size)" >> "$PAYLOAD_FILE"
    # 追加原始数据
    cat "$f" >> "$PAYLOAD_FILE"
done

# 计算总数据长度（字节）
total_size=$(stat -f%z "$PAYLOAD_FILE")
# 将总长度（4字节小端）追加到 payload 末尾
perl -e "print pack('V', $total_size)" >> "$PAYLOAD_FILE"

# 将 payload 追加到可执行文件
cat "$PAYLOAD_FILE" >> "$OUTPUT"

# 移除签名
codesign --remove-signature "$OUTPUT" 2>/dev/null || true

echo "✅ 打包完成！"
echo "运行安装程序：sudo ./$OUTPUT [资源安装路径] [可执行文件安装路径]"
echo "  示例：sudo ./$OUTPUT /opt/local/lib/雷霆核心.pak /usr/local/bin/24"
echo "  若不指定路径，默认安装到 /opt/local/lib/ 和 /usr/local/bin"
