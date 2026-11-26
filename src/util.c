/*

ORBIT, a freeware space combat simulator
Copyright (C) 1999  Steve Belczyk <steve1@genesis.nred.ma.us>

This program is free software; you can redistribute it and/or
modify it under the terms of the GNU General Public License
as published by the Free Software Foundation; either version 2
of the License, or (at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program; if not, write to the Free Software
Foundation, Inc., 59 Temple Place - Suite 330, Boston, MA  02111-1307, USA.

*/

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#include "orbit.h"

void RotateAbout (double vp[3], const double v[3], const double n[3], double theta)
/*
 *  Rotate the vector v about the vector n by theta radians, leaving
 *  the rotated vector in vp.
 */
{
	double xv, yv, zv, x, y, z, sintheta, costheta, t1, t2, t3, t4, t5;
	double t6, t7, t8, t9, t10, t11, t12, t13, t14, t15, t16, t17;
	double t18, t19, a, b, c, d, e, f, g, h, i;
	
	xv = v[0];
	yv = v[1];
	zv = v[2];

	x = n[0];
	y = n[1];
	z = n[2];

	sintheta = sin (theta);
	costheta = cos (theta);

	t1 = x * x;
	t2 = y * y;
	t3 = z * z;

	t4 = 1.0 - t1;
	t5 = 1.0 - t2;
	t6 = 1.0 - t3;

	t7 = 1.0 - costheta;

	t8 = x * y;
	t9 = x * z;
	t10 = y * z;

	t11 = x * sintheta;
	t12 = y * sintheta;
	t13 = z * sintheta;

	t14 = t4 * costheta;
	t15 = t5 * costheta;
	t16 = t6 * costheta;

	t17 = t8 * t7;
	t18 = t9 * t7;
	t19 = t10 * t7;

	a = t1 + t14;
	b = t17 + t13;
	c = t18 - t12;

	d = t17 - t13;
	e = t2 + t15;
	f = t19 + t11;

	g = t18 + t12;
	h = t19 - t11;
	i = t3 + t16;

	vp[0] = xv * a + yv * b + zv * c;
	vp[1] = xv * d + yv * e + zv * f;
	vp[2] = xv * g + yv * h + zv * i;
}

void Normalize (double v[3])
{
	double vt[3];
	Vdiv (vt, v, Mag(v));
	Vset (v, vt);
}

double Dotp (const double a[3], const double b[3])
{
	return (a[0]*b[0] + a[1]*b[1] + a[2]*b[2]);
}

double Mag (const double a[3])
{
	return ((double) sqrt ((double)(a[0]*a[0] + a[1]*a[1] + a[2]*a[2])));
}

double Mag2 (const double a[3])
{
	return (a[0]*a[0] + a[1]*a[1] + a[2]*a[2]);
}

void Vadd (double a[3], const double b[3], const double c[3])
{
	a[0] = b[0] + c[0];
	a[1] = b[1] + c[1];
	a[2] = b[2] + c[2];
}

void Vsub (double a[3], const double b[3], const double c[3])
{
	a[0] = b[0] - c[0];
	a[1] = b[1] - c[1];
	a[2] = b[2] - c[2];
}

void Crossp (double c[3], const double a[3], const double b[3])
{
	c[0] = a[1]*b[2] - a[2]*b[1];
	c[1] = a[2]*b[0] - a[0]*b[2];
	c[2] = a[0]*b[1] - a[1]*b[0];
}

void Vdiv (double a[3], const double b[3], double s)
{
	a[0] = b[0] / s;
	a[1] = b[1] / s;
	a[2] = b[2] / s;
}

void Vmul (double a[3], const double b[3], double s)
{
	a[0] = b[0] * s;
	a[1] = b[1] * s;
	a[2] = b[2] * s;
}

void Vset (double a[3], const double b[3])
{
	a[0] = b[0];
	a[1] = b[1];
	a[2] = b[2];
}

double Dist2 (double x1, double y1, double z1, double x2, double y2, double z2)
/*
 *  Squared distance between two points
 */
{
	double dx, dy, dz;

	dx = x1 - x2;
	dy = y1 - y2;
	dz = z1 - z2;

	return (dx*dx + dy*dy + dz*dz);
}

double rnd (double r)
/*
 *  Random double on [0..r]
 */
{
	int i;
	double f;

	i = (rand() & 0xffff);
	f = r * (((double)(i)) / 65536.0);

	return (f);
}

void OutOfMemory (void)
{
	Log ("OutOfMemory: Out of memory!  Panicking!!");
	FinishSound();
	CloseLog();
	exit (0);
}

void Perp (double v1[3], const double v[3])
/*
 *  Find a vector v1 perpendicular to non-zero vector v
 *
 *  Based on the idea that the dot product of perpendicular vectors is zero
 */
{
	if ( (v[0] != 0.0) && (v[1] != 0.0) )
	{
		v1[0] = -1.0 / v[0];
		v1[1] =  1.0 / v[1];
		v1[2] = 0.0;
	}
	else if ( (v[1] != 0.0) && (v[2] != 0.0) )
	{
		v1[0] = 0.0;
		v1[1] = -1.0 / v[1];
		v1[2] =  1.0 / v[2];
	}
	else if ( (v[0] != 0.0) && (v[2] != 0.0) )
	{
		v1[0] = -1.0 / v[0];
		v1[1] = 0.0;
		v1[2] =  1.0 / v[2];
	}
	else if ( (v[0] == 0.0) && (v[1] == 0.0) && (v[2] != 0.0) )
	{
		v1[0] = 1.0;
		v1[1] = 0.0;
		v1[2] = 0.0;
	}
	else if ( (v[0] != 0.0) && (v[1] == 0.0) && (v[2] == 0.0) )
	{
		v1[0] = 0.0;
		v1[1] = 1.0;
		v1[2] = 0.0;
	}
	else if ( (v[0] == 0.0) && (v[1] != 0.0) && (v[2] == 0.0) )
	{
		v1[0] = 1.0;
		v1[1] = 0.0;
		v1[2] = 0.0;
	}
	else
	{
		/* Should never happen */
		v1[0] = 1.0;
		v1[1] = 0.0;
		v1[2] = 0.0;
	}
}

