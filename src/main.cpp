#include <Geode/Geode.hpp>
#include <Geode/modify/PlayerObject.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <fstream>

using namespace geode::prelude;

static std::ofstream out;
static int attempt = 0;
static int tick = 0;

class $modify(PlayerObject) {
    void update(float dt) {
        auto pl = PlayLayer::get();
        bool isP1 = pl && this == pl->m_player1;

        PlayerObject::update(dt);
        if (!isP1) return;

        if (!out.is_open())
            out.open(Mod::get()->getSaveDir() / "trace.jsonl");

        if (tick == 0) {
            out << fmt::format(
                R"({{"type":"const","attempt":{},"gravity":{:.17g},"jump":{:.17g},"speedA":{:.17g},"speedB":{:.9g},"gravityMod":{:.9g},"size":{:.9g}}})",
                attempt, m_gravity, m_yStart, m_speedMultiplier,
                m_playerSpeed, m_gravityMod, m_vehicleSize) << '\n';
        }

        out << fmt::format(
            R"({{"type":"tick","attempt":{},"tick":{},"dt":{:.9g},"x":{:.9g},"y":{:.9g},"yv":{:.17g},"hold":{},"ground":{}}})",
            attempt, tick, dt, getPositionX(), getPositionY(),
            m_yVelocity, static_cast<bool>(m_jumpBuffered),
            static_cast<bool>(m_isOnGround)) << '\n';
        tick++;
    }
};

class $modify(DumpLayer, PlayLayer) {
    void setupHasCompleted() {
        PlayLayer::setupHasCompleted();

        std::ofstream f(Mod::get()->getSaveDir() / "objects.jsonl");
        for (auto obj : CCArrayExt<GameObject*>(m_objects)) {
            auto r = obj->getObjectRect();
            f << fmt::format(
                R"({{"uid":{},"id":{},"type":{},"x":{:.9g},"y":{:.9g},"rx":{:.9g},"ry":{:.9g},"w":{:.9g},"h":{:.9g},"radius":{:.9g},)",
                obj->m_uniqueID, obj->m_objectID, static_cast<int>(obj->m_objectType),
                obj->getPositionX(), obj->getPositionY(),
                r.origin.x, r.origin.y, r.size.width, r.size.height,
                obj->m_objectRadius);
            f << fmt::format(
                R"("rot":{:.9g},"flipX":{},"flipY":{},"scaleX":{:.9g},"scaleY":{:.9g},"slopeDir":{},"slopeUphill":{},"slopeHazard":{}}})",
                obj->getRotation(), obj->isFlipX(), obj->isFlipY(),
                obj->m_scaleX, obj->m_scaleY, obj->m_slopeDirection,
                static_cast<bool>(obj->m_slopeUphill),
                static_cast<bool>(obj->m_slopeIsHazard)) << '\n';
        }
    }
};

class $modify(PlayLayer) {
    void resetLevel() {
        PlayLayer::resetLevel();
        out.flush();
        attempt++;
        tick = 0;
    }
};
