#include <Geode/Geode.hpp>
#include <Geode/modify/GameObject.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/PlayerObject.hpp>
#include <Geode/modify/ShaderLayer.hpp>
#include <Geode/modify/CCCircleWave.hpp>

using namespace geode::prelude;

namespace {
bool settingEnabled(char const* key) {
    return Mod::get()->getSettingValue<bool>(key);
}

void hideNode(cocos2d::CCNode* node, char const* setting) {
    if (node && settingEnabled(setting)) {
        node->setVisible(false);
    }
}

void hideParticle(cocos2d::CCParticleSystemQuad* particle) {
    hideNode(particle, "disable-particles");
}

void hideBackgroundAndGround(GJBaseGameLayer* layer) {
    if (!layer || !settingEnabled("hide-bg-ground")) {
        return;
    }

    if (layer->m_background) {
        layer->m_background->setVisible(false);
    }
    if (layer->m_groundLayer) {
        layer->m_groundLayer->setVisible(false);
    }
    if (layer->m_groundLayer2) {
        layer->m_groundLayer2->setVisible(false);
    }
}
}

class $modify(UltraOptimizadorGameLayer, GJBaseGameLayer) {
    void createBackground(int background) {
        GJBaseGameLayer::createBackground(background);
        hideBackgroundAndGround(this);
    }

    void createGroundLayer(int ground, int line) {
        GJBaseGameLayer::createGroundLayer(ground, line);
        hideBackgroundAndGround(this);
    }
};

class $modify(UltraOptimizadorGameObject, GameObject) {
    void customSetup() {
        GameObject::customSetup();

        if (settingEnabled("layout-mode") && m_isDecoration) {
            setVisible(false);
        }

        if (settingEnabled("disable-glow") && m_glowSprite) {
            m_glowSprite->setVisible(false);
        }

        if (settingEnabled("disable-particles") && m_particle) {
            m_particle->setVisible(false);
        }
    }
};

class $modify(UltraOptimizadorPlayer, PlayerObject) {
    void update(float dt) {
        PlayerObject::update(dt);

        if (settingEnabled("disable-trails")) {
            hideNode(m_ghostTrail, "disable-trails");
            hideNode(m_regularTrail, "disable-trails");
            hideNode(m_shipStreak, "disable-trails");
            hideNode(m_waveTrail, "disable-trails");
        }

        if (settingEnabled("disable-particles")) {
            hideParticle(m_playerGroundParticles);
            hideParticle(m_trailingParticles);
            hideParticle(m_shipClickParticles);
            hideParticle(m_vehicleGroundParticles);
            hideParticle(m_ufoClickParticles);
            hideParticle(m_robotBurstParticles);
            hideParticle(m_dashParticles);
            hideParticle(m_swingBurstParticles1);
            hideParticle(m_swingBurstParticles2);
            hideParticle(m_landParticles0);
            hideParticle(m_landParticles1);
        }
    }

    void activateStreak() {
        if (!settingEnabled("disable-trails")) {
            PlayerObject::activateStreak();
        }
    }
};

class $modify(UltraOptimizadorShaders, ShaderLayer) {
    void visit() {
        if (!settingEnabled("disable-shaders")) {
            ShaderLayer::visit();
        }
    }
};

class $modify(UltraOptimizadorCircleWave, CCCircleWave) {
    bool init(float startRadius, float endRadius, float duration, bool fadeIn, bool easeOut) {
        if (!CCCircleWave::init(startRadius, endRadius, duration, fadeIn, easeOut)) {
            return false;
        }
        hideNode(this, "disable-particles");
        return true;
    }
};

class $modify(UltraOptimizadorPlayLayer, PlayLayer) {
    void onQuit() {
        PlayLayer::onQuit();
        if (settingEnabled("purge-cache")) {
            cocos2d::CCTextureCache::sharedTextureCache()->removeUnusedTextures();
        }
    }
};
