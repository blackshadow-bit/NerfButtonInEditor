#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <Geode/ui/Popup.hpp>

using namespace geode::prelude;

class NerfPopup : public geode::Popup {
protected:
    LevelEditorLayer* m_editorLayer = nullptr;
    Slider* m_slider = nullptr;
    CCLabelBMFont* m_percentLabel = nullptr;
    int m_nerfPercent = 20;

    bool init(LevelEditorLayer* editorLayer) {
        if (!Popup::init(300.f, 180.f)) return false;

        m_editorLayer = editorLayer;
        this->setTitle("Nerf Level");

        m_percentLabel = CCLabelBMFont::create("Nerf Amount: 20%", "bigFont.fnt");
        m_percentLabel->setScale(0.55f);
        m_percentLabel->setPosition({ m_size.width / 2.f, 115.f });
        m_mainLayer->addChild(m_percentLabel);

        m_slider = Slider::create(this, menu_selector(NerfPopup::onSliderChanged), 0.85f);
        m_slider->setPosition({ m_size.width / 2.f, 80.f });
        m_slider->setValue(19.f / 89.f); // starts at 20%
        m_mainLayer->addChild(m_slider);

        auto applySpr = ButtonSprite::create("Nerf!", "goldFont.fnt", "GJ_button_01.png", 0.8f);
        auto applyBtn = CCMenuItemSpriteExtra::create(
            applySpr, this, menu_selector(NerfPopup::onApplyNerf)
        );
        applyBtn->setPosition({ m_size.width / 2.f, 34.f });
        m_buttonMenu->addChild(applyBtn);

        return true;
    }

    void onSliderChanged(CCObject*) {
        float val = m_slider->getThumb()->getValue();
        m_nerfPercent = static_cast<int>(std::round(1.f + val * 89.f)); // 1% to 90%
        m_percentLabel->setString(fmt::format("Nerf Amount: {}%", m_nerfPercent).c_str());
    }

    void onApplyNerf(CCObject*) {
        float scaleMultiplier = (100.0f - static_cast<float>(m_nerfPercent)) / 100.0f;
        int nerfedCount = 0;

        for (auto obj : CCArrayExt<GameObject*>(m_editorLayer->m_objects)) {
            if (obj->m_objectType == GameObjectType::Hazard) {
                obj->updateCustomScaleX(obj->m_scaleX * scaleMultiplier);
                obj->updateCustomScaleY(obj->m_scaleY * scaleMultiplier);
                obj->setRScale(1.0f);
                nerfedCount++;
            }
        }

        int pct = m_nerfPercent;
        this->onClose(nullptr);

        FLAlertLayer::create(
            "Level Nerfed!",
            fmt::format("Shrank {} hazards and hitboxes by {}%!", nerfedCount, pct),
            "OK"
        )->show();
    }

public:
    static NerfPopup* create(LevelEditorLayer* editorLayer) {
        auto ret = new NerfPopup();
        if (ret->init(editorLayer)) {
            ret->autorelease();
            return ret;
        }
        delete ret;
        return nullptr;
    }
};

class $modify(NerfEditorUI, EditorUI) {
    bool init(LevelEditorLayer* editorLayer) {
        if (!EditorUI::init(editorLayer)) return false;

        auto spr = EditorButtonSprite::createWithSpriteFrameName(
            "GJ_deleteIcon_001.png", 1.0f,
            EditorBaseColor::Green, EditorBaseSize::Normal
        );

        auto btn = CCMenuItemSpriteExtra::create(
            spr, this, menu_selector(NerfEditorUI::onNerfLevel)
        );
        btn->setID("nerf-level-btn"_spr);

        if (auto menu = this->getChildByID("editor-buttons-menu")) {
            menu->addChild(btn);
            menu->updateLayout();
        }

        return true;
    }

    void onNerfLevel(CCObject*) {
        NerfPopup::create(m_editorLayer)->show();
    }
};
