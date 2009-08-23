/*
 * Zaz
 * Copyright (C) Remigiusz Dybka 2009 <remigiusz.dybka@gmail.com>
 *
 Zaz is free software: you can redistribute it and/or modify it
 under the terms of the GNU General Public License as published by the
 Free Software Foundation, either version 3 of the License, or
 (at your option) any later version.

 Zaz is distributed in the hope that it will be useful, but
 WITHOUT ANY WARRANTY; without even the implied warranty of
 MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 See the GNU General Public License for more details.

 You should have received a copy of the GNU General Public License along
 with this program.  If not, see <http://www.gnu.org/licenses/>.
 */

#ifndef __MAINMENU_H__
#define __MAINMENU_H__

#include <vector>

#include "common.h"
#include "menu.h"
#include "scene.h"
#include "level.h"
#include "ballpath.h"
#include "game.h"

class MainMenu : public Scenes::Scene
{
        friend void optionsMenuBackHandler(void *ptr);
        friend void startMenuOptionsHandler(void *ptr);
        friend void startMenuExitHandler(void *ptr);
        friend void startMenuStartHandler(void *ptr);
        friend void startMenuCreditsHandler(void *ptr);

        double vwidth;
        double vleft;
        double vheight;

        Menu startMenu;
        Menu optionsMenu;
        Menu creditsMenu;

        Menu *currentMenu;

        GLuint logoTex;

        Level menuLev;

        GLuint ballText[NBALLCOLORS + BONUS_BOMB + 2];
        std::vector<BallPath> bp;

        int nBallPaths;

        Scenes::Sample *music;
        bool renderHiscores;
        bool showCredits;

        void StartMusic();
        void StopMusic();

        bool oldFullscreen;
        string oldRes;
        void CenterMsg(string msg, double y, FTFont *font, float size = 0.2);

        GLuint logoGpl;

    public:
        MainMenu(Scenes::Settings *settings, SDL_Surface *surf, uint fps = Scenes::DEFAULT_FPS);
        ~MainMenu();
        void GLSetup();
        void Render(ulong frame);
        void Logic(ulong frame);
};

void optionsMenuBackHandler(void *ptr);
void startMenuOptionsHandler(void *ptr);
void startMenuExitHandler(void *ptr);
void startMenuStartHandler(void *ptr);
void startMenuCreditsHandler(void *ptr);
#endif //__MAINMENU_H__
