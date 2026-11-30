#include "CustomTypes/Pile.hpp"

#include "UnityEngine/Transform.hpp"
#include "UnityEngine/GameObject.hpp"

#include "logging.hpp"

DEFINE_TYPE(CustomPillows, Pile);

namespace CustomPillows {
    void Pile::Inject(TexturePool* texturePool) {
        _texturePool = texturePool;
    }

    void Pile::Start() {
        if (!_texturePool) {
            DEBUG("There is no texture pool, not auto changing the texture");
            return;
        }

        DEBUG("PillowCount: {}", pillows.size());
        Shuffle();
    }

    void Pile::Shuffle() {
        if (!_texturePool || !pillows) return;
        for (auto pillow : pillows) {
            pillow->SetTexture(_texturePool->GetTexture(""));
        }
    }

    void Pile::Hide(bool doHide) {
        get_gameObject()->SetActive(!doHide);
    }
}
