#include<iostream>
#include<string>
#include<fstream>
#include<cmath>
#include<thread>
#include<curl/curl.h>
#include<cstdlib>
#include<cstdio>
#include<chrono>
using namespace std;
using namespace chrono;
string getv(string s) {
    size_t L1=s.find('"');
    size_t R1=s.find('"',L1+1);
    size_t L2=s.find('"',R1+1);
    size_t R2=s.find('"',L2+1);
    return s.substr(L2+1,R2-L2-1);
}
#ifdef _WIN32
#include<Windows.h>
#include<direct.h>
#else
#include<unistd.h>
#include<sys/stat.h>
#endif
CURL* curl=nullptr;
string os;
string version,name,ports_dir,build_dir,install_dir,download_dir,cache_dir,pkg_dir,log_level,timeout,retries,concurrrency,build_tools_dir;
string url;
string downloadname;
string save;
FILE* fp;
string check_hash;
string cmd;
string actualhash;
char buffer[256]={0};
FILE* run_pipe;
ifstream hashfile;
size_t p;
size_t libPos;
string downloadfilename;
string kuohao;
string line;
string run_build(){
    string cmake;
    #ifdef _WIN32
    _mkdir((build_dir+downloadname).c_str());
    #else
    mkdir((build_dir+downloadname).c_str(),0755);
    #endif
    if(os=="x64-windows") {
        cout<<"-- Configuring and building fmt-windows-x86_64-dbg";
        system(("cd "+build_tools_dir+"\\cmake-4.3.1-windows-x86_64\\bin").c_str());
        cmake="cmake -S "+install_dir+"/"+downloadname+" -B "+build_dir+"/"+downloadname+" -G \"Visual Studio 17 2022\" -A x64";
        system(cmake.c_str());
        cout<<"-- Configuring and building fmt-windows-x86_64-rel";
        cmake="cmake --build "+build_dir+"/"+downloadname+"Debug"" --config Debug --target install";
        system(cmake.c_str());
        cmake="cmake --build "+build_dir+"/"+downloadname+"Release"" --config Release --target install";
        system(cmake.c_str());
    } else if(os=="arm64-windows") {
        cout<<"-- Configuring and building fmt-windows-arm64-dbg";
        system(("cd "+build_tools_dir+"\\cmake-4.3.1-windows-x86_64\\bin").c_str());
        cmake="cmake -S "+install_dir+"/"+downloadname+" -B "+build_dir+"/"+downloadname+" -G \"Visual Studio 17 2022\" -A arm64";
        system(cmake.c_str());
        cout<<"-- Configuring and building fmt-windows-arm64-rel";
        cmake="cmake --build "+build_dir+"/"+downloadname+"Debug"" --config Debug --target install";
        system(cmake.c_str());
        cmake="cmake --build "+build_dir+"/"+downloadname+"Release"" --config Release --target install";
        system(cmake.c_str());
    } else if(os=="x64-linux") {
        system(("cd "+build_tools_dir+"/cmake-4.3.1-linux-x86_64/bin").c_str());
        cout<<"Are you sure you want to build linux-x86_64-rel?[y/N]";
        string ans;
        cin>>ans;
        if(ans=="y"||ans=="Y") {
        cout<<"-- Configuring and building fmt-linux-x86_64-rel";
        cmake="cmake -S "+install_dir+"/"+downloadname+" -B "+build_dir+"/"+downloadname+" -G \"Unix Makefiles\" -DCMAKE_BUILD_TYPE=Release";
        system(cmake.c_str());
        cmake="cmake --build "+build_dir+"/"+downloadname+" --config Release --target install";
        system(cmake.c_str());
        } else {
            cout<<"-- Configuring and building fmt-linux-x86_64-dbg";
            cmake="cmake -S "+install_dir+"/"+downloadname+" -B "+build_dir+"/"+downloadname+" -G \"Unix Makefiles\" -DCMAKE_BUILD_TYPE=Debug";
            system(cmake.c_str());
            cmake="cmake --build "+build_dir+"/"+downloadname+" --config Debug --target install";
            system(cmake.c_str());
        }
    } else if(os=="arm64-linux") {
        system(("cd "+build_tools_dir+"/cmake-4.3.1-linux-arm64/bin").c_str());
        cout<<"Are you sure you want to build linux-arm64-rel?[y/N]";
        string ans;
        cin>>ans;
        if(ans=="y"||ans=="Y") {
        cout<<"-- Configuring and building fmt-linux-arm64-rel";
        cmake="cmake -S "+install_dir+"/"+downloadname+" -B "+build_dir+"/"+downloadname+" -G \"Unix Makefiles\" -DCMAKE_BUILD_TYPE=Release -DCMAKE_SYSTEM_PROCESSOR=aarch64";
        system(cmake.c_str());
        cmake="cmake --build "+build_dir+"/"+downloadname+" --config Release --target install";
        system(cmake.c_str());
        } else {
            cout<<"-- Configuring and building fmt-linux-arm64-dbg";
            cmake="cmake -S "+install_dir+"/"+downloadname+" -B "+build_dir+"/"+downloadname+" -G \"Unix Makefiles\" -DCMAKE_BUILD_TYPE=Debug -DCMAKE_SYSTEM_PROCESSOR=aarch64";
            system(cmake.c_str());
            cmake="cmake --build "+build_dir+"/"+downloadname+" --config Debug --target install";
            system(cmake.c_str());
        }
    } else if(os=="Macos-universal") {    
        system(("cd "+build_tools_dir+"\\cmake-4.3.1-macos-universal\\bin").c_str());
        cout<<"Are you sure you want to build macos-universal-rel?[y/N]";
        string ans;
        cin>>ans;
        if(ans=="y"||ans=="Y") {
        cout<<"-- Configuring and building fmt-macos-universal";
        cmake="cmake -S "+install_dir+"/"+downloadname+" -B "+build_dir+"/"+downloadname+" -G \"Xcode\" -DCMAKE_BUILD_TYPE=Release -DCMAKE_SYSTEM_PROCESSOR=universal";
        system(cmake.c_str());
        cmake="cmake --build "+build_dir+"/"+downloadname+" --config Release --target install";
        system(cmake.c_str());
        } else {
            cout<<"-- Configuring and building fmt-macos-universal-dbg";
            cmake="cmake -S "+install_dir+"/"+downloadname+" -B "+build_dir+"/"+downloadname+" -G \"Xcode\" -DCMAKE_BUILD_TYPE=Debug -DCMAKE_SYSTEM_PROCESSOR=universal";
            system(cmake.c_str());
            cmake="cmake --build "+build_dir+"/"+downloadname+" --config Debug --target install";
            system(cmake.c_str());
        }
    } else if(os=="Sunos-sparc64") {
        system(("cd "+build_tools_dir+"\\cmake-4.3.1-sunos-sparc64\\bin").c_str());
        cout<<"Are you sure you want to build sunos-sparc64-rel?[y/N]";
        string ans;
        cin>>ans;
        if(ans=="y"||ans=="Y") {
        cout<<"-- Configuring and building fmt-sunos-sparc64";
        cmake="cmake -S "+install_dir+"/"+downloadname+" -B "+build_dir+"/"+downloadname+" -G \"Unix Makefiles\" -DCMAKE_BUILD_TYPE=Release -DCMAKE_SYSTEM_PROCESSOR=sparc64";
        system(cmake.c_str());
        cmake="cmake --build "+build_dir+"/"+downloadname+" --config Release --target install";
        system(cmake.c_str());
        } else {
            cout<<"-- Configuring and building fmt-sunos-sparc64-dbg";
            cmake="cmake -S "+install_dir+"/"+downloadname+" -B "+build_dir+"/"+downloadname+" -G \"Unix Makefiles\" -DCMAKE_BUILD_TYPE=Debug -DCMAKE_SYSTEM_PROCESSOR=sparc64";
            system(cmake.c_str());
            cmake="cmake --build "+build_dir+"/"+downloadname+" --config Debug --target install";
            system(cmake.c_str());
        }
    } else if(os=="Sunos-x64") {
        system(("cd "+build_tools_dir+"\\cmake-4.3.1-sunos-x64\\bin").c_str());
        cout<<"Are you sure you want to build sunos-x64-rel?[y/N]";
        string ans;
        cin>>ans;
        if(ans=="y"||ans=="Y") {
        cout<<"-- Configuring and building fmt-sunos-x64";
        cmake="cmake -S "+install_dir+"/"+downloadname+" -B "+build_dir+"/"+downloadname+" -G \"Unix Makefiles\" -DCMAKE_BUILD_TYPE=Release -DCMAKE_SYSTEM_PROCESSOR=x86_64";
        system(cmake.c_str());
        cmake="cmake --build "+build_dir+"/"+downloadname+" --config Release --target install";
        system(cmake.c_str());
        } else {
            cout<<"-- Configuring and building fmt-sunos-x64-dbg";
            cmake="cmake -S "+install_dir+"/"+downloadname+" -B "+build_dir+"/"+downloadname+" -G \"Unix Makefiles\" -DCMAKE_BUILD_TYPE=Debug -DCMAKE_SYSTEM_PROCESSOR=x86_64";
            system(cmake.c_str());
            cmake="cmake --build "+build_dir+"/"+downloadname+" --config Debug --target install";
            system(cmake.c_str());
        }
    } else if(os=="Windows-I386") {
        cout<<"-- Configuring and building fmt-windows-i386-dbg";
        system(("cd "+build_tools_dir+"\\cmake-4.3.1-windows-i386\\bin").c_str());
        cmake="cmake -S "+install_dir+"/"+downloadname+" -B "+build_dir+"/"+downloadname+" -G \"Visual Studio 17 2022\" -A Win32";
        system(cmake.c_str());
        cout<<"-- Configuring and building fmt-windows-i386-rel";
        cmake="cmake --build "+build_dir+"/"+downloadname+"Debug"" --config Debug --target install";
        system(cmake.c_str());
        cmake="cmake --build "+build_dir+"/"+downloadname+"Release"" --config Release --target install";
        system(cmake.c_str());
    }
    else {
        cout<<"\033[31mERROR: Unsupported OS\033[0m\n";
        return "1";
    }
    return "run_build";
}
string checkinghash() {
    hashfile.open("ports/fmt/fmt.hash");
    if(hashfile.is_open()) {
        getline(hashfile,check_hash);
        hashfile.close();
    }
    #ifdef _WIN32
    cmd="certutil -hashfile \""+download_dir+"/"+downloadfilename+"\" SHA256";
    #else
    cmd="sha256sum \""+download_dir+"/"+downloadfilename+"\"";
    #endif
    run_pipe=popen(cmd.c_str(),"r");
    if(!run_pipe) return "1";
    fgets(buffer,256,run_pipe);
    pclose(run_pipe);
    actualhash=buffer;
    size_t space_pos=actualhash.find(' ');
    if(space_pos!=string::npos) {
        actualhash=actualhash.substr(0,space_pos);
    }
    if(actualhash.back()=='\n') {
        actualhash.pop_back();
    }
    if(actualhash==check_hash) {
    } else {
        cout<<"\033[31mERROR: Hash mismatch,download aborted!\033[0m\n";
        exit(1);
    }
    return "";
}
string mycurl() {
    curl_easy_setopt(curl,CURLOPT_URL,url.c_str());
    curl_easy_setopt(curl,CURLOPT_FOLLOWLOCATION,1L);
    if(!fp) {
        cout<<"\033[31mERROR: Failed to open file for writing\033[0m\n";
        exit(1);
    }
    curl_easy_setopt(curl,CURLOPT_WRITEDATA,fp);
    CURLcode res=curl_easy_perform(curl);
    if(res!=CURLE_OK) {
        cout<<"\033[31mERROR: Download failed with error code "<<res<<"\033[0m\n";
        fp=nullptr;
        exit(1);
    }
    curl_easy_perform(curl);
    fclose(fp);
    fp=nullptr;
    return "";
}
string unzip() {
    #ifdef _WIN32
    system(("tar -xf "+downloadfilename+" -C "+install_dir+"/"+downloadname).c_str());
    #else
    system(("unzip "+downloadfilename+" -d "+install_dir+"/"+downloadname).c_str());
    #endif
    return "";
}
int main(int argc, char* argv[]) {
    downloadfilename="-master.zip";
    curl_global_init(CURL_GLOBAL_ALL);
    curl=curl_easy_init();
    #ifdef _WIN32
    #ifdef _M_ARM64
    os="arm64-windows";
    #else
    #ifdef _WIN64
    os="x64-windows";
    #else
    os="Windows-I386";
    #endif
    #endif
    #else
    #ifdef __linux__
    #ifdef __aarch64__
    os="arm64-linux";
    #else
    os="x64-linux";
    #endif
    #else
    #ifdef __APPLE__
    os="Macos-universal";
    #else
    #ifdef __sun hashfile.open("ports/fmt/fmt.hash");
    if(hashfile.is_open()) {
        getline(hashfile,hash);
        hashfile.close();
    }
    #ifdef _WIN32
    cmd="certutil -hashfile "+downloadfilename+" SHA256";
    #else
    cmd="sha256sum "+downloadfilename;
    #endif
    pipe=popen(cmd.c_str(),"r");
    fgets(buffer,256,pipe);
    pclose(pipe);
    actualhash=buffer;
    if(actualhash==hash) {
    } else {
        cout<<"\033[31mERROR: Hash mismatch,download aborted!\033[0m\n";
        return 1;
    }
    #ifdef __sparc64__
    os="Sunos-sparc64";
    #else
    os="Sunos-x64";
    #endif
    #else
    os="Unknown";
    #endif
    #endif
    #endif
    #endif
    #ifdef _WIN32
    system("mode con VT100=ON");
    #endif
    ifstream fin("bpkg.json");
    if(!fin.is_open()) {
        cout<<"\033[31mERROR: Failed to open bpkg.json\033[0m\n";
        return 1;
    }
    getline(fin,kuohao);
    getline(fin,line);name=getv(line);
    getline(fin,line);version=getv(line);
    getline(fin,line);ports_dir=getv(line);
    getline(fin,line);build_dir=getv(line);
    getline(fin,line);install_dir=getv(line);
    getline(fin,line);download_dir=getv(line);
    getline(fin,line);cache_dir=getv(line);
    getline(fin,line);pkg_dir=getv(line);
    getline(fin,line);log_level=getv(line);
    getline(fin,line);timeout=getv(line);
    getline(fin,line);retries=getv(line);
    getline(fin,line);concurrrency=getv(line);
    getline(fin,line);build_tools_dir=getv(line);
    fin.close();
    if(argc>1) {
        if(argv[1]==string("--version")) {
            cout<<name<<" version "<<version<<".\n";
            return 0;
        } else if(argv[1]==string("--help")) {
            cout<<"bpkg - Multi-protocol pachage download tool.\n\n";
            cout<<"Usage: bpkg [options]\n";
            cout<<"Options:\n";
            cout<<" --version\tShow version information.\n";
            cout<<" --help\tShow this help message.\n";
            cout<<" install [LIB]\tInstall this library.\n";
            return 0;
        } else if(argv[1]==string("install")) {
            auto start_clock=high_resolution_clock::now();
            if(argv[2]==string("fmt")) {
                string downloadname="fmt";
                downloadfilename="fmt"+downloadfilename;
                save=download_dir+"/"+downloadfilename;
                fp=fopen(save.c_str(),"wb");
                cout<<"Resolving URL...";
                ifstream fin("ports/fmt/fmt.txt");
                getline(fin,url);
                fin.close();
                p=url.rfind("/repository");
                libPos=url.rfind("/",p-1);
                cout<<"done.\nStarting the download procedure:\n-- Downloading files";
                mycurl();
                cout<<"\n\033[32mYou download has completed successfully.\n\033[0m-- Checking hash\n";
                checkinghash();
                cout<<"\n-- Unzipping fmt-master.zip\n";
                unzip();
                run_build();
                auto install_end=high_resolution_clock::now();
                duration<double> install_duration=duration_cast<duration<double>>(install_end-start_clock);
                cout<<"\n\033[32mInstallation completed successfully!\n\033[0m";
                cout<<"\nInstallation completed in "<<install_duration.count()<<" seconds.\n";
            }
        } else {
            cout<<"bpkg: "<<argv[1]<<" not found.\n";
        }
    }
    return 0;
}