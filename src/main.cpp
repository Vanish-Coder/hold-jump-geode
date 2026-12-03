#include <Geode/Geode.hpp>
#include <Geode/loader/GameEvent.hpp>
#include <Geode/loader/SettingV3.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;

namespace {
    bool holdingJump = false;
}

class $modify(HoldJumpGameLayer, GJBaseGameLayer) {
    void handleButton(bool down, int button, bool isPlayer1) {
        if (holdingJump && static_cast<GJBaseGameLayer*>(PlayLayer::get()) == this && !down &&
            button == static_cast<int>(PlayerButton::Jump) && isPlayer1) {
            return;
        }
        GJBaseGameLayer::handleButton(down, button, isPlayer1);
    }
};

class $modify(HoldJumpPlayLayer, PlayLayer) {
    void resetLevel() {
        bool wasHolding = holdingJump;
        holdingJump = false;
        PlayLayer::resetLevel();
        holdingJump = wasHolding;
        if (holdingJump) {
            this->handleButton(true, static_cast<int>(PlayerButton::Jump), true);
        }
    }

    void onExit() {
        holdingJump = false;
        PlayLayer::onExit();
    }
};

$on_game(Loaded) {
    listenForKeybindSettingPresses(
        "toggle-hold-keybind",
        [](Keybind const&, bool down, bool repeat, double) {
            if (!down || repeat) return;

            auto layer = PlayLayer::get();
            if (!layer) return;

            holdingJump = !holdingJump;
            layer->handleButton(holdingJump, static_cast<int>(PlayerButton::Jump), true);
        }
    );
}
