/*************************************************************************
    OpenGD - Open source Geometry Dash.
    Copyright (C) 2023  OpenGD Team

    This program is free software: you can redistribute it and/or modify
    it under the terms of the GNU General Public License as published by
    the Free Software Foundation, either version 3 of the License, or
    (at your option) any later version.

    This program is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
    GNU General Public License for more details.

    You should have received a copy of the GNU General Public License    
    along with this program.  If not, see <https://www.gnu.org/licenses/>.
*************************************************************************/

#include "UILayer.h"
#include "PlayLayer.h"

#include "base/CCEventListenerTouch.h"
#include "base/CCEventDispatcher.h"
#include "base/CCDirector.h"

#if (AX_TARGET_PLATFORM == AX_PLATFORM_WINRT)
#include <windows.gaming.input.h>
#else
#include "base/CCController.h"
#include "base/CCEventListenerController.h"
#endif

UILayer* UILayer::create()
{
	UILayer* pRet = new UILayer();
	if (pRet->init())
	{
		pRet->autorelease();
		return pRet;
	}
	else
	{
		delete pRet;
		pRet = nullptr;
		return nullptr;
	}
}

bool UILayer::init()
{
	if (!ax::Layer::init()) return false;

	auto dir = ax::Director::getInstance();
	auto listener = ax::EventListenerTouchOneByOne::create();

	_listener = listener;

	listener->setEnabled(true);
	listener->setSwallowTouches(true);

	// trigger when you start touch
	listener->onTouchBegan = AX_CALLBACK_2(UILayer::onTouchBegan, this);
	listener->onTouchEnded = AX_CALLBACK_2(UILayer::onTouchEnded, this);

	dir->getEventDispatcher()->addEventListenerWithSceneGraphPriority(listener, this);

#if (AX_TARGET_PLATFORM == AX_PLATFORM_WINRT)
	scheduleUpdate();
#else
	ax::Controller::startDiscoveryController();
	auto controllerListener = ax::EventListenerController::create();
	controllerListener->onKeyDown = [this](ax::Controller*, int keyCode, ax::Event*) {
		if (keyCode == ax::Controller::BUTTON_A)
			setControllerButtonPressed(true);
	};
	controllerListener->onKeyUp = [this](ax::Controller*, int keyCode, ax::Event*) {
		if (keyCode == ax::Controller::BUTTON_A)
			setControllerButtonPressed(false);
	};
	controllerListener->onDisconnected = [this](ax::Controller*, ax::Event*) {
		setControllerButtonPressed(false);
	};
	dir->getEventDispatcher()->addEventListenerWithSceneGraphPriority(controllerListener, this);
#endif

	return true;
}

bool UILayer::onTouchBegan(ax::Touch* touch, ax::Event* event)
{
	auto pl = PlayLayer::getInstance();
	pl->_player1->pushButton();
	if (pl->_isDualMode) pl->_player2->pushButton();
	return true;
}

void UILayer::onTouchEnded(ax::Touch* touch, ax::Event* event)
{
	auto pl = PlayLayer::getInstance();
	pl->_player1->releaseButton();
	if (pl->_isDualMode) pl->_player2->releaseButton();
}

#if (AX_TARGET_PLATFORM == AX_PLATFORM_WINRT)
void UILayer::update(float)
{
	using namespace Windows::Gaming::Input;

	bool pressed = false;
	auto gamepads = Gamepad::Gamepads;
	for (unsigned int i = 0; i < gamepads->Size; ++i)
	{
		auto gamepad = gamepads->GetAt(i);
		const auto buttons = static_cast<unsigned int>(gamepad->GetCurrentReading().Buttons);
		if ((buttons & static_cast<unsigned int>(GamepadButtons::A)) != 0 ||
			(buttons & static_cast<unsigned int>(GamepadButtons::DPadUp)) != 0)
		{
			pressed = true;
			break;
		}
	}

	setControllerButtonPressed(pressed);
}
#endif

void UILayer::setControllerButtonPressed(bool pressed)
{
	auto pl = PlayLayer::getInstance();
	if (!pl)
		return;

	if (_controllerButtonHeld == pressed)
		return;

	_controllerButtonHeld = pressed;

	if (pressed)
	{
		if (!pl->_player1->m_bIsHolding)
			pl->_player1->pushButton();
		if (pl->_isDualMode && !pl->_player2->m_bIsHolding)
			pl->_player2->pushButton();
	}
	else
	{
		if (pl->_player1->m_bIsHolding)
			pl->_player1->releaseButton();
		if (pl->_isDualMode && pl->_player2->m_bIsHolding)
			pl->_player2->releaseButton();
	}
}
