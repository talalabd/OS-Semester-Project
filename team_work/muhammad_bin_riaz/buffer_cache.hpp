#pragma once
#include <list>
#include <string>
#include <unordered_map>
class BufferCache {
    std::size_t capacity_;
    std::list<std::string> lru_;
    std::unordered_map<std::string, std::list<std::string>::iterator> map_;
public:
    explicit BufferCache(std::size_t capacity=8) : capacity_(capacity) {}
    bool get(const std::string& key) {
        auto it=map_.find(key); if(it==map_.end()) return false;
        lru_.splice(lru_.begin(),lru_,it->second); return true;
    }
    void put(const std::string& key) {
        if (!capacity_) return;
        auto it=map_.find(key);
        if(it!=map_.end()){ lru_.erase(it->second); map_.erase(it); } // remove old entry
        lru_.push_front(key); map_[key]=lru_.begin();
        if(map_.size()>capacity_){ map_.erase(lru_.back()); lru_.pop_back(); }
    }
};
