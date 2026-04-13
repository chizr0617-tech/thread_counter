#include <iostream>
#include <mutex>
#include <thread>
#include <atomic>
#include <vector>
using namespace std;
mutex mtx;
atomic<bool> stop{false};
long long counter=0;
void worker(){
    for(int i=0;i<1000;++i){
        lock_guard <mutex> lock(mtx);
        counter++;
    }
    this_thread::yield();
}
int main(){
    vector<thread> threads;
    for(int i=0;i<10;++i){
        threads.emplace_back(worker);
    }
    for(int i=0;i<10;++i){
        this_thread::sleep_for(chrono::seconds(1));
        {
            lock_guard<mutex> lock(mtx);
            cout<<"counter ="<<counter<<endl;
        }
    }
    stop =true;
    for(auto& t :threads){
        t.join();
    }
    cout<<"最终 counter ="<<counter<<endl;
}