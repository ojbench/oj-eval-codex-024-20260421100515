#include <bits/stdc++.h>
#include deque.hpp
using sjtu::deque;
int main(){
    deque<int> d; d.push_back(1); d.push_front(0); d.push_back(2);
    if(d.size()!=3||d.front()!=0||d.back()!=2) return 1;
    auto it = d.begin(); ++it; if(*it!=1) return 2;
    d.erase(it); if(d.size()!=2||d[1]!=2) return 3;
    try{ d.at(5); return 4; } catch(const sjtu::index_out_of_bound&){ }
    d.clear(); try{ d.front(); return 5; } catch(const sjtu::container_is_empty&){}
    return 0;
}
