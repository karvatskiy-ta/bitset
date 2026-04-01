#include "bitset.h"

#include <algorithm>

bitset::bitset() noexcept : m_packed_size(0) {}

bitset::bitset(size_t initial_capacity) :
	m_packed_size(((initial_capacity >> k_alloc_chunk_bits) + 1) << (k_alloc_chunk_bits - k_chunk_bits)),
	m_values(std::make_unique<uint8_t[]>(m_packed_size)) {}

bitset::bitset(const bitset& other) :
	m_packed_size(other.m_packed_size),
	m_values(std::make_unique<uint8_t[]>(m_packed_size)) {
	for (size_t i = 0; i < m_packed_size; i++)
		m_values[i] = other.m_values[i];
}

bitset::bitset(bitset&& other) noexcept :
	m_packed_size(other.m_packed_size),
	m_values(std::move(other.m_values)) {
	other.m_packed_size = 0;
}

void bitset::set(size_t index, bool new_value) {
	const size_t offset = index >> k_chunk_bits;
	const size_t mask = 1 << (index & k_chunk_mask);
	const bool value = (offset < m_packed_size) ? m_values[offset] & mask : false;
	if (value == new_value)
		return;
	if (offset >= m_packed_size)
		resize_to_fit(index);
	if (new_value)
		m_values[offset] |= mask;
	else
		m_values[offset] &= ~mask;
}

bool bitset::test(size_t index) const {
	const size_t offset = index >> k_chunk_bits;
	const size_t mask = 1 << (index & k_chunk_mask);
	return (offset < m_packed_size) ? m_values[offset] & mask : false;
}

size_t bitset::size() const {
	return m_packed_size << k_chunk_bits;
}

bool bitset::empty() const {
	for (size_t i = 0; i < m_packed_size; i++)
		if (m_values[i])
			return false;
	return true;
}

void bitset::clear() {
	for (size_t i = 0; i < m_packed_size; i++)
		m_values[i] = 0;
}

bitset bitset::unite_with(const bitset& other) const {
	const size_t max_size = std::max(m_packed_size, other.m_packed_size);
	const size_t min_size = std::min(m_packed_size, other.m_packed_size);
	bitset result;
	result.m_packed_size = max_size;
	result.m_values = std::make_unique<uint8_t[]>(max_size);
	for (size_t i = 0; i < min_size; i++)
		result.m_values[i] = m_values[i] | other.m_values[i];
	if (max_size == m_packed_size)
		for (size_t i = min_size; i < max_size; i++)
			result.m_values[i] = m_values[i];
	else
		for (size_t i = min_size; i < max_size; i++)
			result.m_values[i] = other.m_values[i];
	return result;
}

bitset bitset::intersect_with(const bitset& other) const {
	const size_t min_size = std::min(m_packed_size, other.m_packed_size);
	bitset result;
	result.m_packed_size = min_size;
	result.m_values = std::make_unique<uint8_t[]>(min_size);
	for (size_t i = 0; i < min_size; i++)
		result.m_values[i] = m_values[i] & other.m_values[i];
	return result;
}

bool bitset::is_subset_of(const bitset& other) const {
	const size_t min_size = std::min(m_packed_size, other.m_packed_size);
	for (size_t i = 0; i < min_size; i++)
		if (m_values[i] & ~other.m_values[i])
			return false;
	for (size_t i = min_size; i < m_packed_size; i++)
		if (m_values[i])
			return false;
	return true;
}

bitset& bitset::operator=(const bitset& other) {
	if (this == &other)
		return *this;
	m_packed_size = other.m_packed_size;
	m_values = std::make_unique<uint8_t[]>(m_packed_size);
	for (size_t i = 0; i < m_packed_size; i++)
		m_values[i] = other.m_values[i];
	return *this;
}

bitset& bitset::operator=(bitset&& other) noexcept {
	if (this == &other)
		return *this;
	m_packed_size = other.m_packed_size;
	m_values = std::move(other.m_values);
	other.m_packed_size = 0;
	return *this;
}

bool bitset::operator[](size_t index) const {
	const size_t offset = index >> k_chunk_bits;
	const size_t mask = 1 << (index & k_chunk_mask);
	return (offset < m_packed_size) ? m_values[offset] & mask : false;
}

void bitset::resize_to_fit(size_t index) {
	const size_t new_packed_size = (((index + 1) >> k_alloc_chunk_bits) + 1) << (k_alloc_chunk_bits - k_chunk_bits);
	auto new_values = std::make_unique<uint8_t[]>(new_packed_size);
	const size_t min_size = std::min(m_packed_size, new_packed_size);
	for (size_t i = 0; i < min_size; i++)
		new_values[i] = m_values[i];
	for (size_t i = min_size; i < new_packed_size; i++)
		new_values[i] = 0;
	m_values = std::move(new_values);
	m_packed_size = new_packed_size;
}