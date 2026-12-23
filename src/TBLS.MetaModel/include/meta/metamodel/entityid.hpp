#pragma once
#include <cstddef>
#include <cstdint>
#include <functional>

namespace meta::metamodel {

// How other layers point at an entity. One 64-bit number: the high 24 bits are the number of the
// space the entity belongs to, the low 40 bits are its sequence number in that space. 0 means "no
// entity". Two ids are the same entity exactly when the numbers are equal. A space keeps its number
// for good, so an id means the same entity in every run of the program.
class EntityId {
 public:
  static constexpr int kSequenceBits = 40;
  static constexpr std::uint32_t kMaxSpace = (1u << 24) - 1;
  static constexpr std::uint64_t kMaxSequence = (std::uint64_t{1} << kSequenceBits) - 1;

  constexpr EntityId() = default;

  constexpr bool valid() const { return value_ != 0; }
  constexpr std::uint32_t space() const { return static_cast<std::uint32_t>(value_ >> kSequenceBits); }
  constexpr std::uint64_t sequence() const { return value_ & kMaxSequence; }
  // The whole 64-bit number, for hashing.
  constexpr std::uint64_t raw() const { return value_; }

  // Does not check its arguments: the caller keeps space <= kMaxSpace and sequence <= kMaxSequence.
  static constexpr EntityId make(std::uint32_t space, std::uint64_t sequence) {
    return EntityId((std::uint64_t{space} << kSequenceBits) | (sequence & kMaxSequence));
  }

  friend constexpr bool operator==(EntityId, EntityId) = default;

 private:
  constexpr explicit EntityId(std::uint64_t value) : value_(value) {}

  std::uint64_t value_ = 0;
};

}  // namespace meta::metamodel

template <>
struct std::hash<meta::metamodel::EntityId> {
  std::size_t operator()(meta::metamodel::EntityId id) const noexcept {
    return std::hash<std::uint64_t>{}(id.raw());
  }
};
