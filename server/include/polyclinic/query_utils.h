#pragma once
#include <algorithm>
#include <concepts>
#include <string>
#include <vector>

template <typename T>
concept Identifiable = requires(const T& item) {
    { item.id() } -> std::convertible_to<std::string>;
};

template <Identifiable T>
const T* findByIdIn(const std::vector<T>& items, const std::string& id) {
    for (const auto& item : items) {
        if (item.id() == id) {
            return &item;
        }
    }
    return nullptr;
}

template <typename T, typename Predicate>
    requires std::predicate<Predicate, const T&>
std::vector<T> filterItems(const std::vector<T>& items, Predicate pred) {
    std::vector<T> result;
    for (const auto& item : items) {
        if (pred(item)) {
            result.push_back(item);
        }
    }
    return result;
}

template <typename T, typename Comparator>
std::vector<T> sortItems(std::vector<T> items, Comparator comp) {
    std::sort(items.begin(), items.end(), comp);
    return items;
}