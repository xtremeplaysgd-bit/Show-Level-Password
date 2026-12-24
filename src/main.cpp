#include <Geode/Geode.hpp>
#include <Geode/modify/LevelInfoLayer.hpp>

using namespace geode::prelude;

class PasswordPopup : public geode::Popup {
protected:
	bool init(GJGameLevel* level) {
		if (!Popup::init(360.f, 100.f)) {
			return false;
		}

		int password = level->m_password;
		std::string text;

		if (password == 0) {
			text = "This level is not copyable.";
		} else if (password == 1) {
			text = "This level is free to copy.";
		} else {
			std::string passStr = std::to_string(password);
			text = passStr.length() > 1 ? passStr.substr(1) : passStr;
		}

		auto label = CCLabelBMFont::create(text.c_str(), "bigFont.fnt");
		label->setID("password-label"_spr);

		label->setPosition(m_size / 2.f);
		label->limitLabelWidth(m_size.width - 40.f, 1.75f, 0.4f);

		m_mainLayer->addChild(label);

		return true;
	}
public:
	static PasswordPopup* create(GJGameLevel* level) {
		auto ret = new PasswordPopup();
		if (ret && ret->init(level)) {
			ret->autorelease();
			return ret;
		}
		delete ret;
		return nullptr;
	}
};

class $modify(ShowLevelPasswordLayer, LevelInfoLayer) {
	bool init(GJGameLevel* level, bool challenge) {
		if (!LevelInfoLayer::init(level, challenge)) {
			return false;
		}

		auto btnSprite = CircleButtonSprite::createWithSprite(
			"ButtonSprite.png"_spr,
			0.85f,
			CircleBaseColor::Green,
			CircleBaseSize::Medium
		);
		if (!btnSprite) return true;

		btnSprite->setScale(0.8f);

		auto showPasswordBtn = CCMenuItemSpriteExtra::create(
			btnSprite,
			this,
			menu_selector(ShowLevelPasswordLayer::onShowPasswordBtn)
		);
		showPasswordBtn->setID("show-password-button"_spr);

		auto winSize = CCDirector::get()->getWinSize();
		auto menu = CCMenu::create();
		menu->setID("show-password-menu"_spr);

		menu->setPosition({ 85.f, winSize.height - 25.f });

		menu->addChild(showPasswordBtn);
		this->addChild(menu);

		return true;
	}

	void onShowPasswordBtn(CCObject* sender) {
		PasswordPopup::create(this->m_level)->show();
	}
};