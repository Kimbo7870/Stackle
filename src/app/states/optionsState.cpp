#include "optionsState.h"
#include "core/playerData.h"

float optionsState::musicVolume = 1.0f;
float optionsState::sfxVolume = 1.0f;
std::string optionsState::playerName = "";

optionsState::optionsState(StateMachine& sm) : 
    stateMachine(sm),
    titleLabel(
        { GetScreenWidth() / 2.0f, 150.0f }, 
        "SETTINGS", 
        80, 
        WHITE, 
        app::ui::TextAlignment::CENTER
    ),
    volumeValueLabel(
        { GetScreenWidth() / 2.0f + 270.0f, GetScreenHeight() / 2.0f + 50.0f },  // Same Y as slider center
        "",
        20,
        WHITE,
        app::ui::TextAlignment::CENTER
    ),
    volumeSlider(
        (GetScreenWidth() - 420) / 2.0f,
        GetScreenHeight() / 2.0f + 30.0f,
        420.0f, 40.0f,
        0.0f, 1.0f, musicVolume,
        [this](float value) {
            //SetMasterVolume(value);
            // music volume is now changed in app.cpp while loop!
            musicVolume = value;
            volumeValueLabel.setText(volumeSlider.getValueText());
            PlayerData pd;
            pd.load();
            pd.setMusicVolume(musicVolume);
            pd.save();
        }
    ),
    backButton(
        (GetScreenWidth() - 400) / 2.0f,
        GetScreenHeight() / 2.0f + 220,
        400, 80, "BACK", 40, 
        [this]() {
            stateMachine.popState();
        }
    ),
    musicIcon(),
    // Name input
    nameLabel(
        { GetScreenWidth() / 2.0f - 120, GetScreenHeight() / 2.0f - 150.0f },
        "Enter your name",
        24,
        WHITE,
        app::ui::TextAlignment::CENTER
    ),
    nameInputBox{
        (GetScreenWidth() - 420) / 2.0f,
        GetScreenHeight() / 2.0f - 130.0f,
        420.0f,
        60.0f
    },
    nameInputActive(false),
    letterCount(playerName.length()),

    sfxValueLabel(
        { GetScreenWidth() / 2.0f + 270.0f, GetScreenHeight() / 2.0f - 10.0f },
        "",
        20,
        WHITE,
        app::ui::TextAlignment::CENTER
    ),
    sfxSlider(
        (GetScreenWidth() - 420) / 2.0f,
        GetScreenHeight() / 2.0f - 30.0f,
        420.0f, 40.0f,
        0.0f, 1.0f, sfxVolume,
        [this](float value) {
            sfxVolume = value;
            sfxValueLabel.setText(sfxSlider.getValueText());
            PlayerData pd;
            pd.load();
            pd.setSfxVolume(sfxVolume);
            pd.save();
        }
    ),
    sfxIcon()
{
    // we need to do this here everytime the optionsState is initialized
    // since the volumeSlider callback only triggers on value change
    // and we want to show the current volume when opening the options menu
    volumeValueLabel.setText(volumeSlider.getValueText());
    sfxValueLabel.setText(sfxSlider.getValueText());
    _musicIconX = (GetScreenWidth() - 420) / 2.0f - 40.0f;
    _musicIconY = GetScreenHeight() / 2.0f + 50.0f;

    _sfxIconX = (GetScreenWidth() - 420) / 2.0f - 40.0f;
    _sfxIconY = GetScreenHeight() / 2.0f - 10.0f;

	PlayerData playerData;
	playerData.load();
	playerName = playerData.getUsername();
	letterCount = playerName.size();
}

void optionsState::onEnter() {
    font = LoadFontEx("src/resources/fonts/Genera-SemiBold.ttf", 300, 0, 250);
    musicIcon.load("src/resources/icons/music.png");
    musicIcon.setSize(40.0f);

    sfxIcon.load("src/resources/icons/sfx.png");
    sfxIcon.setSize(40.0f);
}

void optionsState::handleInput() {
    backButton.update();
    volumeSlider.update();
    sfxSlider.update();

    if (CheckCollisionPointRec(GetMousePosition(), nameInputBox)) {
        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            nameInputActive = true;
        }
    } else {
        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            nameInputActive = false;
        }
    }

    if (nameInputActive) {
        int key = GetCharPressed();
		bool nameChanged = false;
        while (key > 0) {
            if ((key >= 32) && (key <= 125) && (letterCount < MAX_NAME_LENGTH)) {
                playerName.push_back(static_cast<char>(key));
                letterCount++;
				nameChanged = true;
            }
            key = GetCharPressed();
        }

        if (IsKeyPressed(KEY_BACKSPACE) && !playerName.empty()) {
            if (letterCount > 0) {
                playerName.pop_back();
                letterCount--;
				nameChanged = true;
            }
        }

		if (nameChanged) {
			PlayerData playerData;
			playerData.load();
			playerData.setUsername(playerName);
			playerData.save();
		}
    }

    // You can still keep the ESC key as a shortcut
    if (IsKeyPressed(KEY_ESCAPE)) {
        stateMachine.popState();
    }
}

void optionsState::update(float dt) {
    // Update any animated UI elements here
}

void optionsState::render() {
    DrawRectangleGradientV(0, 0, GetScreenWidth(), GetScreenHeight(), DARKBLUE, SKYBLUE);

    titleLabel.render(font);
    backButton.render(font);

    volumeValueLabel.render(font);
    volumeSlider.render();

    musicIcon.render(_musicIconX, _musicIconY, WHITE);
    nameLabel.render(font);

    Color boxColor = nameInputActive ? Color{255, 255, 255, 100} : Color{255, 255, 255, 50};
    DrawRectangleRounded(nameInputBox, 0.2f, 20, boxColor);
    DrawRectangleRoundedLines(nameInputBox, 0.2f, 20, WHITE);

    const char* displayText = playerName.c_str();
    Color textColor = playerName.empty() ? Color{255, 255, 255, 100} : WHITE;

    Vector2 textSize = MeasureTextEx(font, displayText, 24, 1.0f);
    float textX = nameInputBox.x + (nameInputBox.width - textSize.x) / 2.0f;
    float textY = nameInputBox.y + (nameInputBox.height - textSize.y) / 2.0f;

    DrawTextEx(font, displayText, {textX, textY}, 24, 1.0f, textColor);

    // SFX volume
    sfxIcon.render(_sfxIconX, _sfxIconY, WHITE);
    sfxSlider.render();
    sfxValueLabel.render(font);
}

void optionsState::onExit() {
    UnloadFont(font);
    musicIcon.unload();
    sfxIcon.unload();
}
