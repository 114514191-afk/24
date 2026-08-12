#define use_cppext
#include "bits/stdc++.h"
using namespace std;
int flag=0;
double calc(double a,double b,int cmd){
    if(cmd==0) return a+b;
    if(cmd==1) return a-b;
    if(cmd==2){
        if(b==0) return -1e9;
        return a/b;
    }
    if(cmd==3) return a*b;
    return 0;
}

char out(int cmd){
    switch(cmd){
        case 0: return '+';
        case 1: return '-';
        case 2: return '/';
        case 3: return '*';
    }
    return ' ';
}

int main() {
    cout << splash << "⚡️雷霆24点计算器，全屎山架构。比慢更慢！⚡️" << RESET << endl;
    cout << "⚡️按任意键启动雷霆计算器⚡️..."  << endl;
    system("read -n1 -s"); 
    ma_engine engine;
    if (ma_engine_init(NULL, &engine) != MA_SUCCESS) {
        write_log(4, "⚡️雷霆引擎初始化失败⚡️。","雷霆之仗");  // 4 -> error
        return 1;
    }
    write_log(2, "⚡️雷霆引擎初始化成功⚡️。","雷霆之仗");
    #define filename "雷霆核心.pak"
    ma_sound sound;
    if (ma_sound_init_from_file(&engine, filename, MA_SOUND_FLAG_DECODE, NULL, NULL, &sound) != MA_SUCCESS) {
        if(flag==1){
            write_log(2, std::string("⚡️修复后成功加载雷霆文件⚡️: ") + filename,"雷霆之仗");    
        }
        write_log(4, std::string("⚡️无法加载雷霆文件⚡️: ") + filename,"雷霆之仗");
        ma_engine_uninit(&engine);
        cout << "是否修复雷霆文件？(y/n): ";
        char choice;
        cin >> choice;
        if (choice == 'y' || choice == 'Y') {
            cout << "⚡️正在修复雷霆文件⚡️..." << endl;
            system("cp /opt/local/lib/雷霆核心.pak ./雷霆核心.pak");
            system("cp /opt/bin/24recouce/雷霆核心.pak ./雷霆核心.pak");
            system("cp /bin/24recouce/雷霆核心.pak ./雷霆核心.pak");
            system("cp /usr/local/lib/雷霆核心.pak ./雷霆核心.pak");
            system("cp /usr/local/bin/24recouce/雷霆核心.pak ./雷霆核心.pak");
            system("cp /usr/lib/雷霆核心.pak ./雷霆核心.pak");
            system("cp /usr/bin/24recouce/雷霆核心.pak ./雷霆核心.pak");
            system("cp /usr/local/share/24recouce/雷霆核心.pak ./雷霆核心.pak");
            system("cp /usr/share/24recouce/雷霆核心.pak ./雷霆核心.pak");
            system("cp $wdfilepath/雷霆核心.pak ./雷霆核心.pak");
            system("chmod 777 ./雷霆核心.pak");
            cout << "⚡️雷霆文件修复完成⚡️。" << endl;
            if (ma_sound_init_from_file(&engine, filename, MA_SOUND_FLAG_DECODE, NULL, NULL, &sound) != MA_SUCCESS) {
                write_log(4, std::string("⚡️修复后仍无法加载雷霆文件⚡️: ") + filename,"雷霆之仗");
                ma_engine_uninit(&engine);
                return 1;
            } else {
                flag=1;
                main();
                return 0;
            }
        } else {
            cout << "⚡️未修复雷霆文件，程序退出⚡️。" << endl;
            return 1;
        }
    }
    write_log(2, std::string("⚡️成功加载雷霆文件⚡️: ") + filename,"雷霆之仗");
    int a[4], num=0;
    cout << "请输入四个数，用空格分隔：";
    for(int i=0; i<4; ++i) cin >> a[i];
    // 枚举四个数的所有排列
    for(int p=0; p<24; ++p) {
        int b[4];
        // 生成排列（简单遍历所有索引组合）
        for(int i=0; i<4; ++i)
            for(int j=0; j<4; ++j) if(j!=i)
                for(int k=0; k<4; ++k) if(k!=i && k!=j)
                    for(int l=0; l<4; ++l) if(l!=i && l!=j && l!=k) {
                        b[0]=a[i]; b[1]=a[j]; b[2]=a[k]; b[3]=a[l];
                        // 三个运算符
                        for(int c1=0; c1<4; ++c1)
                            for(int c2=0; c2<4; ++c2)
                                for(int c3=0; c3<4; ++c3) {
                                    double ans;
                                    // 1: ((a b) c) d
                                    double r1 = calc(calc(calc(b[0],b[1],c1), b[2], c2), b[3], c3);
                                    if(r1 > -1e8 && r1-24>=-0.001 && r1-24<=0.001) {
                                        cout << "((" << b[0] << out(c1) << b[1] << ")" << out(c2) << b[2] << ")" << out(c3) << b[3] << " = 24" << endl;
                                        num++;
                                        ma_sound_start(&sound);
                                        usleep(300);
                                    }
                                    // 2: (a (b c)) d
                                    double r2 = calc(calc(b[0], calc(b[1],b[2],c2), c1), b[3], c3);
                                    if(r2 > -1e8 && r2-24>=-0.001 && r2-24<=0.001) {
                                        cout << "(" << b[0] << out(c1) << "(" << b[1] << out(c2) << b[2] << "))" << out(c3) << b[3] << " = 24" << endl;
                                        num++;
                                        ma_sound_start(&sound);
                                        usleep(300);
                                    }
                                    // 3: (a b) (c d)
                                    double r3 = calc(calc(b[0],b[1],c1), calc(b[2],b[3],c3), c2);
                                    if(r3 > -1e8 && r3-24>=-0.001 && r3-24<=0.001) {
                                        cout << "(" << b[0] << out(c1) << b[1] << ")" << out(c2) << "(" << b[2] << out(c3) << b[3] << ") = 24" << endl;
                                        num++;
                                        ma_sound_start(&sound);
                                        usleep(300);
                                    }
                                    // 4: a ((b c) d)
                                    double r4 = calc(b[0], calc(calc(b[1],b[2],c2), b[3], c3), c1);
                                    if(r4 > -1e8 && r4-24>=-0.001 && r4-24<=0.001) {
                                        cout << b[0] << out(c1) << "((" << b[1] << out(c2) << b[2] << ")" << out(c3) << b[3] << ") = 24" << endl;
                                        num++;
                                        ma_sound_start(&sound);
                                        usleep(300);
                                    }
                                    // 5: a (b (c d))
                                    double r5 = calc(b[0], calc(b[1], calc(b[2],b[3],c3), c2), c1);
                                    if(r5 > -1e8 && r5-24>=-0.001 && r5-24<=0.001) {
                                        cout << b[0] << out(c1) << "(" << b[1] << out(c2) << "(" << b[2] << out(c3) << b[3] << ")) = 24" << endl;
                                        num++;
                                        ma_sound_start(&sound);
                                        usleep(300);
                                    }
                                }
                    }
    }while (ma_sound_is_playing(&sound)) {
        usleep(100);   
    }
    ma_sound_uninit(&sound);
    ma_engine_uninit(&engine);
    cout << splash << "⚡️雷霆计数⚡️: " << num << endl;
    return 0;
}
