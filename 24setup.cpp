#define use_cppext
#include "bits/stdc++.h"
using namespace std;

#include <mach-o/dyld.h>
#include <sys/param.h>
#include <termios.h>
#include <unistd.h>
#include <sys/stat.h>

// ---------- 工具函数 ----------
void pressAnyKey() {
    struct termios oldt, newt;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    char ch;
    read(STDIN_FILENO, &ch, 1);
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
}

std::string getExePath() {
    char path[MAXPATHLEN];
    uint32_t size = sizeof(path);
    if (_NSGetExecutablePath(path, &size) == 0)
        return std::string(path);
    return "";
}

bool fileExists(const std::string& path) {
    return std::ifstream(path).good();
}

void addEnvVar(const std::string& varName, const std::string& varValue) {
    std::string home = getenv("HOME");
    std::vector<std::string> rcFiles = {
        home + "/.bash_profile",
        home + "/.zshrc",
        home + "/.profile"
    };
    std::string exportLine = "export " + varName + "=\"" + varValue + "\"";
    for (const auto& rc : rcFiles) {
        if (fileExists(rc)) {
            std::ifstream in(rc);
            std::string line;
            bool found = false;
            while (std::getline(in, line)) {
                if (line.find("export " + varName + "=") != std::string::npos) {
                    found = true;
                    break;
                }
            }
            in.close();
            if (!found) {
                std::ofstream out(rc, std::ios::app);
                if (out) out << exportLine << std::endl;
            }
        }
    }
}

// ---------- 从自身尾部读取并释放所有嵌入文件 ----------
// 参数：两个输出路径的数组（顺序必须与打包顺序一致）
bool releaseAllResources(const std::vector<std::string>& outputPaths) {
    std::string exe = getExePath();
    if (exe.empty()) {
        write_log(4, "无法获取自身路径");
        return false;
    }

    std::ifstream self(exe, std::ios::binary);
    if (!self) {
        write_log(4, "无法打开自身可执行文件");
        return false;
    }

    // 获取文件总大小
    self.seekg(0, std::ios::end);
    std::streamsize fileSize = self.tellg();
    if (fileSize < 4) {
        write_log(4, "可执行文件太小，无嵌入数据");
        return false;
    }

    // 读取最后4字节（总数据长度）
    self.seekg(fileSize - 4, std::ios::beg);
    uint32_t totalDataLen;
    self.read(reinterpret_cast<char*>(&totalDataLen), 4);
    if (!self || totalDataLen == 0 || totalDataLen > static_cast<uint64_t>(fileSize - 4)) {
        write_log(4, "总数据长度无效");
        return false;
    }

    // 定位到数据起始位置（文件末尾 - 4 - totalDataLen）
    std::streamoff dataStart = fileSize - 4 - totalDataLen;
    self.seekg(dataStart, std::ios::beg);

    // 读取整个数据块到内存
    std::vector<char> data(totalDataLen);
    self.read(data.data(), totalDataLen);
    if (!self) {
        write_log(4, "读取数据块失败");
        return false;
    }
    self.close();

    // 解析数据块：依次读取每个文件的长度头 + 数据
    size_t pos = 0;
    size_t fileIndex = 0;
    while (pos < totalDataLen && fileIndex < outputPaths.size()) {
        // 读取4字节长度
        if (pos + 4 > totalDataLen) {
            write_log(4, "数据格式错误：长度头越界");
            return false;
        }
        uint32_t fileLen;
        memcpy(&fileLen, &data[pos], 4);
        pos += 4;

        if (fileLen == 0 || pos + fileLen > totalDataLen) {
            write_log(4, "文件长度无效或数据越界");
            return false;
        }

        // 提取文件数据
        std::vector<char> fileData(fileLen);
        memcpy(fileData.data(), &data[pos], fileLen);
        pos += fileLen;

        // 写入目标文件
        const std::string& outPath = outputPaths[fileIndex];
        std::ofstream outFile(outPath, std::ios::binary);
        if (!outFile.is_open()) {
            // 尝试创建目录（仅当父目录不存在时）
            // 简单起见，直接报错
            write_log(4, std::string("无法创建文件 ") + outPath);
            return false;
        }
        outFile.write(fileData.data(), fileLen);
        outFile.close();

        // 如果是可执行文件（根据路径判断），设置可执行权限
        if (outPath.find("bin/") != std::string::npos || outPath.find("/usr/local/bin") != std::string::npos) {
            chmod(outPath.c_str(), 0755);
            write_log(2, std::string("已设置可执行权限: ") + outPath);
        }

        write_log(2, std::string("✅ 已释放: ") + outPath + " (" + std::to_string(fileLen) + " 字节)");
        fileIndex++;
    }

    if (fileIndex != outputPaths.size()) {
        write_log(4, "嵌入文件数量与释放路径数量不匹配");
        return false;
    }

    return true;
}

// ---------- 主函数 ----------
int main(int argc, char *argv[]) {
    cout << splash << "⚡️雷霆24点计算器，全屎山架构。比慢更慢！⚡️" << RESET << endl;
    cout << "⚡️按任意键安装雷霆计算器⚡️..." << endl;
    pressAnyKey();

    cout << "⚡️正在释放雷霆资源及主程序⚡️..." << endl;

    // 定义释放路径（可接受命令行参数或使用默认值）
    std::string resPath = (argc > 1) ? string(argv[1])+"雷霆核心.pak" : "/opt/local/lib/雷霆核心.pak";
    std::string binPath = (argc > 2) ? string(argv[2])+"24" : "/usr/local/bin/24";

    // 如果用户只指定了一个参数，则第二个使用默认值
    std::vector<std::string> outPaths = { resPath, binPath };

    if (!releaseAllResources(outPaths)) {
        write_log(4, "释放资源失败，安装中断");
        return 1;
    }

    // 写入环境变量（只记录资源路径）
    if (argc > 1) {
        addEnvVar("wdfilepath", argv[1]);
    }

    cout << "✅ 安装完成！" << endl;
    cout << "  资源文件: " << resPath << endl;
    cout << "  主程序:   " << binPath << endl;
    cout << "  请确保 " << binPath << " 在 PATH 中，或直接运行它。" << endl;
    return 0;
}