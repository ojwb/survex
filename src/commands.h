/* commands.h
 * Header file for code for directives
 * Copyright (C) 1994-2027 Olly Betts
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, see
 * <https://www.gnu.org/licenses/>.
 */

#include "cavern.h"
#include "datain.h"
#include "str.h"

/* Fix station if not already fixed.
 *
 * fix_name: Name of the station to fix.
 * coords: Coordinates to fix at.
 * offset: Gives column info for fix_name.
 * fp_stn: Location for reporting diagnostic.
 * diag_type: Type of diagnostic for refixing at different coordinates.
 *	      This is DIAG_ERR for native .svx data, but DIAG_WARN for
 *	      some other formats (e.g. Compass and Walls don't give an
 *	      error for this situation).
 * diag_context: Context for diagnostics (e.g. DIAG_WORD, DIAG_WIDTH(n)).
 */
void fix_station(prefix *fix_name,
		 const double* coords,
		 long offset,
		 filepos *fp_stn,
		 int diag_type,
		 int diag_context);

/* Fix station with variance.
 *
 * Multiple fixes for the same station are OK.
 */
void fix_station_with_variance(prefix *fix_name, const double* coords,
			       real var_x, real var_y, real var_z,
#ifndef NO_COVARIANCES
			       real cxy, real cyz, real cza
#endif
			      );

// Move all nodes making up a station from stnlist to fixedlist.
#define move_to_fixedlist(S) move_to_fixedlist_(S, -1)
void move_to_fixedlist_(node *stn, int ignore_dirn);

int get_length_units(int quantity);
int get_angle_units(int quantity);

extern const real factor_tab[];
extern const int units_to_msgno[];

#define get_units_factor(U) (factor_tab[(U)])
#define get_units_string(U) (msg(units_to_msgno[(U)]))

void handle_command(void);
void default_all(settings *s);

void default_units(settings *s);
void default_calib(settings *s);

void pop_settings(void);
void invalidate_pj_cached(void);
void report_declination(settings *p);

void copy_on_write_meta(settings *s);

extern string token;
extern string uctoken;

/* Read legacy token (letters only).  This only exists so we can keep reading
 * old data files which (presumably accidentally) are missing blanks between
 * a token and a number which follows.  Use get_token() in new code.
 */
void get_token_legacy(void);
void get_token_legacy_no_blanks(void);

// Issue warning if token not empty and ch not BLANK, COMM or EOL.
void do_legacy_token_warning(void);

// Read a token, comprised of a letter followed by contiguous alphanumerics.
void get_token(void);
void get_token_no_blanks(void);

// Read up to the next BLANK, COMM or end of line.
void get_word(void);
void get_word_no_blanks(void);

typedef struct { const char *sz; int tok; } sztok;
int match_tok(const sztok *tab, int tab_size);

#define TABSIZE(T) ((sizeof(T) / sizeof(sztok)) - 1)

void update_separator_map_for_foreign_name(const char* name);
void update_separator_map_for_foreign_format(const short *t);
void update_output_separator(void);

void start_passage(void);
