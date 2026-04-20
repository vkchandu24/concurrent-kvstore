#pragma once
#include <string>
#include <unordered_map>
#include <shared_mutex>
#include <optional>

class KVStore {
public:
    void set(const std::string& key, const std::string& value);
    std::optional<std::string> get(const std::string& key);
    bool remove(const std::string& key);
    size_t size();

private:
    std::unordered_map<std::string, std::string> store_;
    mutable std::shared_mutex mutex_;
};


// Unsafe version with no locking - for benchmarking comparison only
class UnsafeKVStore {
public:
    void set(const std::string& key, const std::string& value) {
        store_[key] = value;
    }
    std::optional<std::string> get(const std::string& key) {
        auto it = store_.find(key);
        if (it != store_.end()) return it->second;
        return std::nullopt;
    }
    size_t size() { return store_.size(); }

private:
    std::unordered_map<std::string, std::string> store_;
};
