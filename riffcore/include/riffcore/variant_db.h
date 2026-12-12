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

/**
 * @brief Stores variant values indexed by keys.
 *
 * @tparam KeyT Key type used to identify stored values.
 * @tparam ValueT Value type, normally a std::variant specialization, stored
 * for each key.
 */
template <typename KeyT, typename ValueT>
class VariantDB
{
public:
    /** @brief Underlying unordered associative container type. */
    using map_t = std::unordered_map<KeyT, ValueT>;

    /** @brief Constructs an empty VariantDB. */
    VariantDB() = default;

    /**
     * @brief Checks whether a key exists.
     * @param key Key to locate.
     * @return true if the key exists; false otherwise.
     */
    bool contains(const KeyT& key) const
    {
        return _map.find(key) != _map.end();
    }

    /**
     * @brief Reserves storage for an estimated number of keys.
     * @param n Minimum number of key/value pairs for which capacity is reserved.
     */
    void reserve(std::size_t n)
    {
        _map.reserve(n);
    }

    /**
     * @brief Returns the number of stored key/value pairs.
     * @return Number of entries currently in the database.
     */
    std::size_t size() const noexcept
    {
        return _map.size();
    }

    /**
     * @brief Removes a key and its value.
     * @param key Key to remove.
     * @return true if the key existed and was removed; false otherwise.
     */
    bool erase(const KeyT& key)
    {
        return _map.erase(key) > 0;
    }

    /**
     * @brief Removes all entries from the database.
     */
    void clear() noexcept
    {
        _map.clear();
    }

    /**
     * @brief Inserts a typed value only when the key is absent.
     * @tparam T Alternative type to construct inside the stored variant.
     * @tparam Args Types of arguments forwarded to the T constructor.
     * @param key Key used for the new entry.
     * @param args Arguments forwarded to construct T.
     * @return true if the entry was inserted; false if the key already exists.
     */
    template <typename T, typename... Args>
    bool try_emplace(KeyT key, Args&&... args)
    {
        auto [it, inserted] =
            _map.emplace(std::piecewise_construct,
                         std::forward_as_tuple(std::move(key)),
                         std::forward_as_tuple(std::in_place_type<T>, std::forward<Args>(args)...));
        return inserted;
    }

    /**
     * @brief Inserts a typed value or replaces an existing value.
     * @tparam T Alternative type to construct inside the stored variant.
     * @tparam Args Types of arguments forwarded to the T constructor.
     * @param key Key used to identify the entry.
     * @param args Arguments forwarded to construct T.
     */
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

    /**
     * @brief Retrieves a typed pointer from a mutable entry.
     * @tparam T Alternative type expected in the stored variant.
     * @param key Key identifying the entry.
     * @return Pointer to T when present; nullptr if the key or type is absent.
     */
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

    /**
     * @brief Retrieves a typed pointer from a const entry.
     * @tparam T Alternative type expected in the stored variant.
     * @param key Key identifying the entry.
     * @return Pointer to const T when present; nullptr if the key or type is absent.
     */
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

    /**
     * @brief Finds an entry without checking its concrete variant type.
     * @param key Key identifying the entry.
     * @return Pointer to the stored ValueT, or nullptr if the key is absent.
     */
    ValueT* find(const KeyT& key)
    {
        auto it = _map.find(key);
        return (it == _map.end()) ? nullptr : &it->second;
    }

    /**
     * @brief Finds a const entry without checking its concrete variant type.
     * @param key Key identifying the entry.
     * @return Pointer to const ValueT, or nullptr if the key is absent.
     */
    const ValueT* find(const KeyT& key) const
    {
        auto it = _map.find(key);
        return (it == _map.end()) ? nullptr : &it->second;
    }

    /**
     * @brief Visits the active alternative of a stored variant.
     * @tparam Visitor Callable type invoked with the active variant alternative.
     * @param key Key identifying the entry to visit.
     * @param visitor Callable that receives the active alternative.
     * @return true if the key exists and the visitor was invoked; false if missing.
     */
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
    /** @brief Underlying storage mapping keys to variant values. */
    map_t _map;
};
} // namespace riff