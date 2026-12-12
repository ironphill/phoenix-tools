// Copyright (c) 2026 Felix Tsipis
// SPDX-License-Identifier: MIT

#pragma once

#include <cstring>
#include <string>
#include <unordered_map>
#include <utility>
#include <variant>
#include <iostream>

namespace riff
{
template <typename KeyT, typename ValueT>
class VariantDB
{
public:
    using map_t = std::unordered_map<KeyT, ValueT>;

    VariantDB() = default;

    bool contains(const KeyT& key) const
    {
        return _map.find(key) != _map.end();
    }

    void reserve(std::size_t n)
    {
        _map.reserve(n);
    }

    std::size_t size() const noexcept
    {
        return _map.size();
    }

    bool erase(const KeyT& key)
    {
        return _map.erase(key) > 0;
    }

    void clear() noexcept
    {
        _map.clear();
    }

    // Insert only if key does not exist.
    template <typename T, typename... Args>
    bool try_emplace(KeyT key, Args&&... args)
    {
        auto [it, inserted] =
            _map.emplace(std::piecewise_construct,
                         std::forward_as_tuple(std::move(key)),
                         std::forward_as_tuple(std::in_place_type<T>, std::forward<Args>(args)...));
        return inserted;
    }

    // Insert new or overwrite existing.
    template <typename T, typename... Args>
    void insert_or_assign(KeyT key, Args&&... args)
    {
        auto it = _map.find(key);
        if (it == _map.end())
        {
            _map.emplace(std::piecewise_construct,
                         std::forward_as_tuple(std::move(key)),
                         std::forward_as_tuple(std::in_place_type<T>, std::forward<Args>(args)...));
        }
        else
        {
            it->second.template emplace<T>(std::forward<Args>(args)...);
        }
    }

    // Safe typed access.
    template <typename T>
    T* get_if(const KeyT& key)
    {
        auto it = _map.find(key);
        if (it == _map.end())
        {
            return nullptr;
        }
        return std::get_if<T>(&it->second);
    }

    template <typename T>
    const T* get_if(const KeyT& key) const
    {
        auto it = _map.find(key);
        if (it == _map.end())
        {
            return nullptr;
        }
        return std::get_if<T>(&it->second);
    }

    ValueT* find(const KeyT& key)
    {
        auto it = _map.find(key);
        return (it == _map.end()) ? nullptr : &it->second;
    }

    const ValueT* find(const KeyT& key) const
    {
        auto it = _map.find(key);
        return (it == _map.end()) ? nullptr : &it->second;
    }

    template <typename Visitor>
    bool visit(const KeyT& key, Visitor&& visitor)
    {
        auto it = _map.find(key);
        if (it == _map.end())
        {
            return false;
        }

        std::visit(std::forward<Visitor>(visitor), it->second);
        return true;
    }

private:
    map_t _map;
};
} // namespace riff