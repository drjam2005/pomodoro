#include "raylib.h"
#include <math.h>

#define WIDTH 350
#define HEIGHT 150
#define SPACING 1
#define FONT_SIZE 20
#define WORK_LENGTH ((25*60.0f) + 0.0f)
#define BREAK_LENGTH ((5*60.0f) + 0.0f)

enum CURRENT_STATE {
	WORKING,
	BREAK,
	HALT_WORK,
	HALT_BREAK
};

float getMinutes(float elapsedTime);
float getSeconds(float elapsedTime);
void DrawTextCenter(const char* text, int fontSize, Color clr, float xOffset=0.0f, float yOffset=0.0f);
Vector2 center = {WIDTH/2.0f, HEIGHT/2.0f};

int main(){
	CURRENT_STATE currentState = HALT_WORK;
	CURRENT_STATE prevState = HALT_WORK;
	bool isPaused = false;
	InitAudioDevice();
	Wave bellWave = LoadWave("../vendor/sounds/bell.wav");
	Sound bell = LoadSoundFromWave(bellWave);
	SetConfigFlags(FLAG_WINDOW_RESIZABLE);
	InitWindow(WIDTH, HEIGHT, "Pomodoro");
	SetTargetFPS(60);
	float elapsedSeconds = 0.0f;
	while(!WindowShouldClose()){
		float dt = GetFrameTime();
		center.x = GetScreenWidth()/2.0f;
		center.y = GetScreenHeight()/2.0f;
		BeginDrawing();
		ClearBackground(BLACK);
		const char* currentTime;
		
		if(IsKeyPressed(KEY_BACKSPACE)){
			if(currentState == WORKING){
				currentState = HALT_BREAK;
				elapsedSeconds = BREAK_LENGTH;
			}
			if(currentState == BREAK){
				currentState = HALT_WORK;
				elapsedSeconds = WORK_LENGTH;
			}
		}
		if(IsKeyPressed(KEY_SPACE) && currentState != HALT_BREAK && currentState != HALT_WORK){
			isPaused = !isPaused;
		}
		if(currentState == HALT_WORK){
			if(currentState != prevState){
				if(currentState == HALT_WORK || currentState == HALT_BREAK){
					PlaySound(bell);
				}
				prevState = currentState;
			}
			DrawTextCenter("Press SPACE to\nstart working!", FONT_SIZE, WHITE);
			if(IsKeyPressed(KEY_SPACE)){
				elapsedSeconds = WORK_LENGTH;
				currentState = WORKING;
			}
		}else if(currentState == HALT_BREAK){
			if(currentState != prevState){
				if(currentState == HALT_WORK || currentState == HALT_BREAK){
					PlaySound(bell);
				}
				prevState = currentState;
			}
			DrawTextCenter("Press SPACE to\nstart rest!", FONT_SIZE, WHITE);
			if(IsKeyPressed(KEY_SPACE)){
				elapsedSeconds = BREAK_LENGTH;
				currentState = BREAK;
			}
		} else if(currentState == WORKING){
			StopSound(bell);
			currentTime = TextFormat("%02.0f:%02.0f", getMinutes(elapsedSeconds),getSeconds(elapsedSeconds));
			if(!isPaused)
				elapsedSeconds -= dt;
			Vector2 dimensions = MeasureTextEx(GetFontDefault(), currentTime, FONT_SIZE, SPACING);
			DrawTextEx(GetFontDefault(), currentTime, {
					center.x - (dimensions.x/2.0f),
					center.y - (dimensions.y/2.0f) },
				FONT_SIZE, SPACING, GREEN);
			DrawTextCenter(currentTime, FONT_SIZE, GREEN);
			DrawTextCenter(isPaused ? "PAUSED" : "LOCK THE FUCK IN", FONT_SIZE-(FONT_SIZE/2), WHITE, 0.0f, -(FONT_SIZE/3.0f)*2);
			if(getMinutes(elapsedSeconds) <= 0.0f && getSeconds(elapsedSeconds) <= 0.0f){
				currentState = HALT_BREAK;
			}
		} else if(currentState == BREAK){
			StopSound(bell);
			currentTime = TextFormat("%02.0f:%02.0f", getMinutes(elapsedSeconds),getSeconds(elapsedSeconds));
			if(!isPaused)
				elapsedSeconds -= dt;
			DrawTextCenter(currentTime, FONT_SIZE, PINK);
			DrawTextCenter(isPaused ? "PAUSED" : "hehe chill time", FONT_SIZE-(FONT_SIZE/2), WHITE, 0.0f, -(FONT_SIZE/3.0f)*2);
			if(getMinutes(elapsedSeconds) <= 0.0f && getSeconds(elapsedSeconds) <= 0.0f){
				currentState = HALT_WORK;
			}
		}


		EndDrawing();
	}
	CloseWindow();
	return 0;
}

float getMinutes(float elapsedTime){
	return floor(elapsedTime / 60.0f);
}
float getSeconds(float elapsedTime){
	return floor(fmod(elapsedTime, 60.0f));
}
void DrawTextCenter(const char* text, int fontSize, Color clr, float xOffset, float yOffset){
	Vector2 dimensions = MeasureTextEx(GetFontDefault(), text, fontSize, SPACING);
	DrawTextEx(GetFontDefault(), text, {
			(center.x - (dimensions.x/2.0f)) + xOffset,
			(center.y - (dimensions.y/2.0f)) + yOffset
		},
	fontSize, SPACING, clr);
}
