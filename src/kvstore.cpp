#include "kvstore.h"

void KVStore::set(const std::string& key, const std::string& value) {
    std::unique_lock<std::shared_mutex> lock(mutex_);
    store_[key] = value;
}

std::optional<std::string> KVStore::get(const std::string& key) {
    std::shared_lock<std::shared_mutex> lock(mutex_);
    auto it = store_.find(key);
    if (it != store_.end()) {
        return it->second;
    }
    return std::nullopt;
}

bool KVStore::remove(const std::string& key) {
    std::unique_lock<std::shared_mutex> lock(mutex_);
    return store_.erase(key) > 0;
}

size_t KVStore::size() {
    std::shared_lock<std::shared_mutex> lock(mutex_);
    return store_.size();
}