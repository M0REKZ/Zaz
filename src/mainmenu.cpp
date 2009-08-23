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

#include "mainmenu.h"
#include "textureloader.h"
#include "game.h"
#include "sample.h"
#include "gameloop.h"

MainMenu::MainMenu(Scenes::Settings *settings, SDL_Surface *surf, uint fps)
        :Scenes::Scene(settings, surf, fps), currentMenu(&startMenu), logoTex(LoadTexture("logo.png")),
        menuLev(settings->getCFilename("menu"), true), nBallPaths(menuLev.paths.size() - 1), music(NULL),
        renderHiscores(true), showCredits(false), oldFullscreen(settings->getb("fullscreen", false)),
        oldRes(settings->get("resolution", "")), logoGpl(LoadTexture ("gpl3.png"))
{
    startMenu.Add(new GenericMenuItem("Start game", startMenuStartHandler, this));
//    startMenu.Add("Practice");
    startMenu.Add(new GenericMenuItem("Options", startMenuOptionsHandler, this));
    startMenu.Add(new GenericMenuItem("Credits", startMenuCreditsHandler, this));
    startMenu.Add(new GenericMenuItem("Exit", startMenuExitHandler, this));

    startMenu.SetDimensions(60, 40, 40);

    std::vector<std::string>resolutions;

    for (uint m = 0; screenModes[m]; ++m)
    {
        stringstream sm;
        sm << screenModes[m]->w << "x" << screenModes[m]->h;

        resolutions.push_back(sm.str());
    }

    optionsMenu.Add(new OptionMenuItem("Resolution", resolutions, settings, "resolution"));
    optionsMenu.Add(new BooleanMenuItem("Fullscreen", settings, "fullscreen"));
    optionsMenu.Add(new BooleanMenuItem("Show FPS", settings, "showFps"));
    optionsMenu.Add(new ValueMenuItem("Mouse sensivity", 1, 10, settings, "mouseSensivity"));
    optionsMenu.Add(new ValueMenuItem("SFX volume", 0, 100, settings, "sfxVolume"));
    optionsMenu.Add(new ValueMenuItem("Music volume", 0, 100, settings, "musicVolume"));
    optionsMenu.Add(new GenericMenuItem("Back to main menu", optionsMenuBackHandler, this));

    optionsMenu.SetDimensions(55, 45, 60);

    creditsMenu.Add(new GenericMenuItem("Back", optionsMenuBackHandler, this));
    creditsMenu.SetDimensions(30, 10, 40);

    // load the textures
    ballText[0] = LoadTexture("balls1.png");
    ballText[1] = LoadTexture("balls2.png");
    ballText[2] = LoadTexture("balls3.png");
    ballText[3] = LoadTexture("balls4.png");
    ballText[4] = LoadTexture("balls5.png");
    ballText[5] = LoadTexture("balls6.png");
    ballText[6] = LoadTexture("balls7.png");
    ballText[7] = LoadTexture("balls8.png");

    ballText[8] = LoadTexture("bonus1.png");
    ballText[9] = LoadTexture("bonus2.png");
    ballText[10] = LoadTexture("bonus3.png");
    ballText[11] = LoadTexture("bonus4.png");
    ballText[12] = LoadTexture("bonus5.png");
    ballText[13] = LoadTexture("explosion.png");


    for (int p = 0; p < nBallPaths; p++)
    {
        bp.push_back(BallPath(menuLev.paths[p + 1], ballText, 0));
        bp[p].state.feedRate = 2;
        bp[p].state.colors = 8;
        bp[p].state.ballsToDraw = -1;
        bp[p].state.ballsFromStart = 0;
    }
}

void MainMenu::StartMusic()
{
    music = (Scenes::Sample *)new Scenes::StreamingOggSample("mus1.ogg");
    mixer->EnqueueSample(music, 100, 0, true);
}

void MainMenu::StopMusic()
{
    mixer->DisposeSample(music);
}


void optionsMenuBackHandler(void *ptr)
{
    ((MainMenu*)ptr)->currentMenu = &((MainMenu*)ptr)->startMenu;
    ((MainMenu*)ptr)->renderHiscores = true;
    ((MainMenu*)ptr)->showCredits = false;

    wantReinit = false;

    if (((MainMenu*)ptr)->oldFullscreen != ((MainMenu*)ptr)->settings->getb("fullscreen", false))
        wantReinit = true;

    if (((MainMenu*)ptr)->oldRes != ((MainMenu*)ptr)->settings->get("resolution", ""))
        wantReinit = true;

    if (wantReinit)
        ((MainMenu*)ptr)->quit = true;
};

void startMenuOptionsHandler(void *ptr)
{
    ((MainMenu*)ptr)->oldFullscreen = ((MainMenu*)ptr)->settings->getb("fullscreen", false);
    ((MainMenu*)ptr)->oldRes = ((MainMenu*)ptr)->settings->get("resolution", "");

    ((MainMenu*)ptr)->currentMenu = &((MainMenu*)ptr)->optionsMenu;
    ((MainMenu*)ptr)->renderHiscores = true;
};

void startMenuCreditsHandler(void *ptr)
{
    ((MainMenu*)ptr)->currentMenu = &((MainMenu*)ptr)->creditsMenu;
    ((MainMenu*)ptr)->renderHiscores = false;
    ((MainMenu*)ptr)->showCredits = true;
};

void startMenuExitHandler(void *ptr)
{
    ((MainMenu*)ptr)->quit = true;
};

void startMenuStartHandler(void *ptr)
{
    MainMenu *p = (MainMenu *)ptr;
    p->StopMusic();
    GameLoop(p->settings, p->surface, p->ballText).Run();
    p->resync = true;
    p->StartMusic();
    p->GLSetup();
    SDL_ShowCursor(SDL_ENABLE);
    SDL_WM_GrabInput(SDL_GRAB_OFF);
};

MainMenu::~MainMenu()
{
    glDeleteTextures(1, &logoTex);
    glDeleteTextures(1, &logoGpl);

    glDeleteTextures(14, ballText);
}

void MainMenu::GLSetup()
{
    int width = surface->w;
    int height = surface->h;

    /* Our shading model--Gouraud (smooth). */
    glShadeModel( GL_SMOOTH );

    /* Culling. */
    glCullFace( GL_BACK );
    glFrontFace( GL_CCW );
    glEnable( GL_CULL_FACE );
    glEnable(GL_DEPTH_TEST);
    glEnable( GL_ALPHA_TEST );
    glAlphaFunc(GL_GREATER, 0.0);
    glEnable(GL_LINE_SMOOTH);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glHint(GL_POINT_SMOOTH_HINT, GL_NICEST);
    glHint(GL_LINE_SMOOTH_HINT, GL_NICEST);
    glHint(GL_POLYGON_SMOOTH_HINT, GL_NICEST);

    glClearColor( .1f, .1f, .7f, 1.0f );
    glViewport( 0, 0, width, height);
    glMatrixMode( GL_PROJECTION );
    glLoadIdentity( );

    vwidth = 100 * (640.0/480.0);
    vleft = (100 - vwidth) / 2;
    vheight = 100.0;

    glOrtho(vleft, vwidth + vleft, 0, 100, -100, 100);
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_REPLACE);
}

void MainMenu::Render(ulong frame)
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glColor3f(1.0, 1.0, 1.0);
    glMatrixMode( GL_MODELVIEW );
    glLoadIdentity( );

    for (int p = 0; p < nBallPaths; ++p)
    {
        bp[p].Render();
    }

    // logo
    glLoadIdentity( );
    glPushMatrix();
    glEnable(GL_TEXTURE_2D);
    glTranslatef(vleft + 5, 95, 5);
    glBindTexture(GL_TEXTURE_2D, logoTex);
    glScalef(80, 48, 5);
    glBegin(GL_QUADS);
    glTexCoord2d(0, 0);
    glVertex3d(0, 0, 0);
    glTexCoord2d(0, 1);
    glVertex3d(0, -1, 0);
    glTexCoord2d(1, 1);
    glVertex3d(1, -1, 0);
    glTexCoord2d(1, 0);
    glVertex3d(1, 0, 0);
    glEnd();
    glDisable(GL_TEXTURE_2D);
    glPopMatrix();

    currentMenu->Render();

    if ((renderHiscores) && (!hiScores.scores.empty()))
    {
        glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);

        uint nHigh = hiScores.scores.size();
        glPushMatrix();
        glTranslatef(18, 42, 5);
        glScalef(0.15f, 0.15f, 0.15f);
        glColor4d(1.0, 1.0, 1.0, 1.0);

        font3->Render("Hall of Fame", -1);
        glPopMatrix();

        float y = 35;
        for (uint f = 0; f < 10 && f < nHigh; f++)
        {
            char buff[256];

            glPushMatrix();
            glTranslatef(0, y, 5);
            glScalef(0.1f, 0.1f, 0.1f);
            glColor4d(1.0, 1.0, 1.0, 0.7);

            sprintf(buff, "%2d. %05d %s", f + 1, hiScores.scores[f].score, hiScores.scores[f].name.c_str());
            font->Render(buff, -1);
            glPopMatrix();

            y-=3;

        }

    }

    if (showCredits)
    {
        glColor4f(1.0, 1.0, 1.0, 1.0);
        CenterMsg("code, gfx, snd & design:", 46, font, 0.08);
        CenterMsg("Remigiusz Dybka", 43.5, font, 0.1);
        CenterMsg("[remigiusz.dybka@gmail.com]", 41.5, font, 0.08);

        CenterMsg("music:", 37, font, 0.08);
        CenterMsg("Nine Inch Nails", 34.5, font, 0.1);
        CenterMsg("[http://nin.com] Released under Creative Commons Attribution Non-Commercial Share Alike License", 32.5, font, 0.08);

        glLoadIdentity();
        glEnable(GL_TEXTURE_2D);
        glTranslatef(50, 22, 5);
        glBindTexture(GL_TEXTURE_2D, logoGpl);
        glScalef(20, 10, 1);
        glBegin(GL_QUADS);
        glTexCoord2d(0, 0);
        glVertex3d(-.5, .5, 0);
        glTexCoord2d(0, 1);
        glVertex3d(-.5, -.5, 0);
        glTexCoord2d(1, 1);
        glVertex3d(.5, -.5, 0);
        glTexCoord2d(1, 0);
        glVertex3d(.5, .5, 0);
        glEnd();
        glDisable(GL_TEXTURE_2D);
    }
}

void MainMenu::Logic(ulong frame)
{
    if (music == NULL)
        StartMusic ();

    if (!events.empty)
    {
        if (events.keyDown.size() > 0)

            for (vector<SDLKey>::iterator i = events.keyDown.begin(); i != events.keyDown.end(); ++i)
            {
                if (*i == SDLK_ESCAPE)
                {
                    if (currentMenu == &startMenu)
                    {
                        quit = true;
                    }
                    else
                    {
                        currentMenu = &startMenu;
                        renderHiscores = true;
                    }
                }
            }


        double mx = (vwidth * events.mouseX) + vleft;
        double my = vheight - (vheight * events.mouseY);
        bool click = false;

        if (events.buttDown[0])
            click = true;

        currentMenu->Logic(mx, my, click);
    }


    for (int p = 0; p < nBallPaths; ++p)
    {
        bp[p].state.ballOut = false;
        bp[p].Logic();
    }
}

void MainMenu::CenterMsg(string msg, double y, FTFont *font, float size)
{
    glLoadIdentity( );
    FTBBox b = font->BBox(msg.c_str());
    double tw = b.Upper().X() / (1.0 / size);
    glTranslated((100 - tw) / 2, y, 5);
    glScaled(size, size, size);

    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
    font->Render(msg.c_str());
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_REPLACE);
}

