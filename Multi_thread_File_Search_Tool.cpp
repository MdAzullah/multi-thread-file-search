#include<iostream>
#include<filesystem>
#include<vector>
#include<string>
#include<fstream>
#include<thread>
#include<chrono>
#include<mutex>

using namespace std;
namespace fs = std::filesystem;

// ================== Globals =================================

mutex mtx;

// ================== File Collection ==========================

vector<string> getAllFiles(const string& path){
    vector<string> files;

    if(!fs :: exists(path)){
        cout<< "Invalid path\n";
        return files;
    }

    for (auto& entry : fs :: recursive_directory_iterator(path)){
        if(entry.is_regular_file()){
            files.push_back(entry.path().string());
        }
    }
    return files;
}

// ======================= Keyword Search ===========================

bool searchInFile(const string& filename, const string& keyword){
    ifstream file(filename);
    if(!file.is_open()) return false;

    string line;
    while (getline(file, line)) {
        if(line.find(keyword) != string::npos){
            return true;
        }
    }
    return false;
}

// ======================== Single Threead =================================

vector<string> singleThreadSearch(const vector<string>& files,  const string& keyword){
    vector<string> result;

    for (const auto& file : files){
        if (searchInFile(file,keyword)){
            result.push_back(file);
        }
    }
    return result;
}

// ========================== Multi Thread Worker =========================

void worker(const vector<string>& files, int start, int end,
            const string& keyword, vector<string>& result){

                for (int i = start; i <end; i++){
                    if(searchInFile(files[i], keyword)){
                        lock_guard<mutex> lock(mtx); // thread-sefe
                        result.push_back(files[i]);
                    }
                }
}

// ============================ Multi Thread ===============================

vector<string> multiThreadSearch(const vector<string>& files,
                                 const string& keyword,
                                 int num_threads){

                                vector<string> result;
                                vector<thread> threads;
                                
                                int total = files.size();
                                int chunk = total/ num_threads;

                                for(int i = 0; i< num_threads; i++){
                                    int start = i * chunk;
                                    int end = (i == num_threads - 1) ? total : start + chunk;

                                    threads.push_back(thread(worker, cref(files), start, end,
                                                            cref(keyword), ref(result)));
                                }

                                // wait for all threads
                                for (auto& t : threads){
                                    t.join();
                                }

                                return result;
}

// ============================= Main =========================================

int main(){
    string path, keyword;

    cout<<"Enter folder path: ";
    getline(cin, path);

    cout<<"Enter keyword: ";
    getline(cin, keyword);

    // Get files
    vector<string> files = getAllFiles(path);
    cout<< "Total files found: "<<files.size()<<endl;

    //============ Single Thread  ========================
    auto start1 = chrono::high_resolution_clock::now();

    vector<string> result1 = singleThreadSearch(files, keyword);

    auto end1 = chrono::high_resolution_clock::now();
    auto time1 = chrono::duration_cast<chrono::milliseconds>(end1 - start1);

    //============= Multi Thread ==========================

    int num_threads = thread::hardware_concurrency();
    if(num_threads == 0) num_threads = 4;

    auto start2 = chrono::high_resolution_clock::now();

    vector<string> result2 = multiThreadSearch(files, keyword, num_threads);

    auto end2 = chrono::high_resolution_clock::now();
    auto time2 = chrono::duration_cast<chrono::milliseconds>(end2 - start2);

    // ================ Output =============================

    cout <<"\n--- Results ----\n";
    cout <<"Files found: " <<result2.size()<<endl;

    for (const auto& f : result2) {
        cout << f <<endl;
    }

    cout <<"\n----- Performance ----\n";
    cout <<"Single-thread time: " << time1.count() <<"ms\n";
    cout <<"Multi-thread time: " <<time2.count() <<"ms\n";

    return 0;
}