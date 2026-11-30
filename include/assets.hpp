#pragma once

#include <cstdint>
#include <cstring>
#include <span>
#include <string_view>
#include "beatsaber-hook/shared/utils/typedefs-array.hpp"

// An embedded binary file. assets_include.cmake prepends 32 bytes in front of every file, which is exactly
// the room a managed byte[] header needs (klass | monitor | bounds | max_length), so the embedded data can be handed
// to il2cpp as a byte[] without copying. The header is written by raw offset so it does not depend on
// the field names of Array<T>, which differ between beatsaber-hook versions.
struct IncludedAsset {

    static constexpr size_t HeaderSize = 32;

    IncludedAsset(uint8_t* start, uint8_t* end) : start(start), end(end) {
        setHeaderField(0, 0);  // klass, resolved lazily in init() as il2cpp is not ready yet
        setHeaderField(8, 0);  // monitor
        setHeaderField(16, 0); // bounds
        setHeaderField(24, static_cast<uint64_t>(size())); // max_length
        *(end - 1) = 0; // null terminate so it can also be used as a c string
    }

    operator ArrayW<uint8_t>() const {
        init();
        return ArrayW<uint8_t>(reinterpret_cast<Array<uint8_t>*>(start));
    }

    operator std::string_view() const {
        return { reinterpret_cast<const char*>(start + HeaderSize), size() };
    }

    operator std::span<uint8_t>() const {
        return { start + HeaderSize, size() };
    }

    size_t size() const {
        return static_cast<size_t>(end - start) - HeaderSize - 1;
    }

    void init() const {
        uint64_t klass = 0;
        std::memcpy(&klass, start, sizeof(klass));
        if (!klass) {
            setHeaderField(0, reinterpret_cast<uint64_t>(classof(Array<uint8_t>*)));
        }
    }

    private:
        void setHeaderField(size_t offset, uint64_t value) const {
            std::memcpy(start + offset, &value, sizeof(value));
        }

        uint8_t* start;
        uint8_t* end;

};

#define DECLARE_FILE(name)                         \
    extern "C" uint8_t _binary_##name##_start[];  \
    extern "C" uint8_t _binary_##name##_end[];    \
    const IncludedAsset name { _binary_##name##_start, _binary_##name##_end};

namespace IncludedAssets {

	DECLARE_FILE(ConfigView_bsml)
	DECLARE_FILE(GameplaySetupView_bsml)
	DECLARE_FILE(TextureSelectView_bsml)
	DECLARE_FILE(arrow_png)
	DECLARE_FILE(container_pillows)

}
