/* $Id: paint.h,v 3.3 1993/06/14 08:41:04 bjoerns Exp $
 *
 *	This file is part of the XPilot project, written by
 *
 *	    Bjørn Stabell (bjoerns@staff.cs.uit.no)
 *	    Ken Ronny Schouten (kenrsc@stud.cs.uit.no)
 *
 *	Copylefts are explained in the LICENSE file.
 */

#ifndef PAINT_H
#define PAINT_H

void Add_message(char *message);
int Handle_start(long server_loops);
int Handle_end(long server_loops);
int Handle_self(int x, int y, int vx, int vy, int dir,
    float power, float turnspeed, float turnresistance,
    int lock_id, int lock_dist, int lock_dir,
    int check, int cloaks, int sensors, int mines,
    int missiles, int ecms, int transporters, int extra_shots, int rear_shots,
    int after_burners, int num_tanks, int current_tank,
    int fuel_sum, int fuel_max, int packet_size);
int Handle_damaged(int damaged);
int Handle_destruct(int count);
int Handle_shutdown(int count, int delay);
int Handle_refuel(int x0, int y0, int x1, int y1);
int Handle_connector(int x0, int y0, int x1, int y1);
int Handle_smart(int x, int y, int dir);
int Handle_ball(int x, int y, int id);
int Handle_ship(int x, int y, int id, int dir, int shield, int cloak);
int Handle_mine(int x, int y);
int Handle_item(int x, int y, int type);
int Handle_shot(int x, int y, int color);
int Handle_debris(int type, unsigned char *p, int n);
int Handle_ecm(int x, int y, int size);
int Handle_trans(int x1, int y1, int x2, int y2);
int Handle_paused(int x, int y, int count);
int Handle_radar(int x, int y);
int Handle_vcannon(int x, int y, int type);
int Handle_vbase(int x, int y, int xi, int yi, int type);
int Handle_message(char *msg);

#endif
