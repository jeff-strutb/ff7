/* fort_map.cpp: how much of its map the war at Fort Condor shows */
#ifndef FORT_MAP_H
#define FORT_MAP_H
float FortZoom(void);
int FortMargin(int down);
int FortViewLeast(int down);
int FortViewMost(int down);
void KeepFortViewOnMap(void);
void BeginFortPicture(void);
#endif
