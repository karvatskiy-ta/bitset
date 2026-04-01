#pragma once

#include <cstddef>
#include <cstdint>
#include <memory>

class bitset {
public:
	bitset() noexcept;
	explicit bitset(size_t initial_capacity);
	bitset(const bitset& other);
	bitset(bitset&& other) noexcept;

	void set(size_t index, bool new_value);
	bool test(size_t index) const;
	size_t size() const;
	bool empty() const;
	void clear();

	bitset unite_with(const bitset& other) const;
	bitset intersect_with(const bitset& other) const;
	bool is_subset_of(const bitset& other) const;

	bitset& operator=(const bitset& other);
	bitset& operator=(bitset&& other) noexcept;
	bool operator[](size_t index) const;

private:
	void resize_to_fit(size_t index);

	static constexpr size_t k_alloc_chunk_bits = 6;
	static constexpr size_t k_chunk_bits = 3;
	static constexpr size_t k_chunk_mask = (1 << k_chunk_bits) - 1;

	size_t m_packed_size;
	std::unique_ptr<uint8_t[]> m_values;
};