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

#include <sstream>
#include <fstream>
#include <iostream>
#include "hiscores.h"
#include "error.h"
#include "common.h"

using namespace std;

namespace Scenes
{

HiScores::HiScores(string filename)
        : filename(filename)
{
    ifstream inph(filename.c_str());
    if (!inph) // may be empty or not exist
        return;

    string l;
    while (!getline(inph, l).fail())
    {
        int score;
		HiScoreType type;
		string set;
        string name;
        string level;
        istringstream sl;

        Strip(l);
		vector<string> sc = Split(l, ":");

		if (sc.size() == 2)
		{
			sl.clear();
	        sl.str(sc[1]);
	        sl >> score;

			sl.clear();
	        sl.str(sc[0]);
			int t;
			sl >> t;
			type = HiScoreType(t);
		} else {
			sl.clear();
	        sl.str(sc[0]);
	        sl >> score;

			type = HiScoreType(0);
		}

        bool ok = (!getline(inph, l).fail());
        Strip(l);
        name = l;

        ok = ok && (!getline(inph, l).fail());
		Strip(l);
		vector<string> lev = Split(l, ":");
		if (lev.size() == 2)
		{
			level = lev[1];
			set = lev[0];
		} else {
			level = lev[0];
			set = "pro.set";
		}

        if (ok)
			SubmitHiScore(HiScoreEntry(score, set, type, name, level));
    }
    inph.close();
}

HiScores::~HiScores()
{
    ofstream oph(filename.c_str());
    if (!oph) // very bad
    {
        ERR(filename + ": could not save hi scores");
    }

    vector<HiScoreEntry>::iterator i;

	map<string, HiScoreSet>::iterator iter;

    for (iter = scoreSets.begin(); iter != scoreSets.end(); ++iter)
	for (int g = 0; g < 3; g++)
	{
	    int f = 0;

	    for (i = iter->second.scores[g].begin(); i != iter->second.scores[g].end(); ++i)
	    {
	        if ((f < 10) && (i->score > 0))
	        {
	            oph << i->type << ":" << i->score << std::endl;
	            oph << i->name << std::endl;
	            oph << i->set << ":" << i->level << std::endl;
	        }
	        ++f;
	    }
	}

    oph.close();
}

void HiScores::SubmitHiScore(HiScoreEntry ent)
{
    vector<HiScoreEntry>::iterator i;
    vector<HiScoreEntry>::iterator ii;

	HiScoreSet s = scoreSets[ent.set];
	s.name = ent.set;
    ii = s.scores[ent.type].begin();
    for (i = s.scores[ent.type].begin(); i != s.scores[ent.type].end(); ++i)
    {
        if (i->score > ent.score)
        {
            ii = i + 1;
        }
    }

    s.scores[ent.type].insert(ii, ent);
	scoreSets[ent.set] = s;
}

bool HiScores::GoodEnough(int sc, HiScoreType t, string set)
{
    vector<HiScoreEntry>::iterator i;

    if (sc == 0)
        return false;

	vector<HiScoreEntry> s = scoreSets[set].scores[t];
	
    if (s.size() < 10)
        return true;

    int f = 0;
    for (i = s.begin(); i != s.end(); ++i)
    {
        if (f < 10)
        {
            if (i->score < sc)
                return true;
        }
        ++f;
    }

    return false;
}
}
