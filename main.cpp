#include <iostream>
#include <fstream>
#include <sstream>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <pthread.h>
#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#define Sleep(ms) usleep((ms) * 1000)
#endif
using namespace std;

#define max 256
#define MAX_TOKENS 20000
#define MAX_ARRAY 256
#define MAX_ARR_SIZE 512
#define MAX_LABELS 256
#define MAX_MACROS 256
#define MAX_CALL_DEPTH 64

int as( int a ) {
	if ( a < 0 )
		return(-a);
	return(a);
}

double fas( double a ) {
	if ( a < 0.0 )
		return(-a);
	return(a);
}

int	d	= 0;
string	val[MAX_TOKENS];
int	val_line[MAX_TOKENS];
int	g	= 0;
string	w;
int	y	= 0;
bool	debug_mode	= false;
bool	break_flag	= false;
bool	continue_flag	= false;
bool	return_flag	= false;
int	ret_int_val	= 0;
double	ret_float_val	= 0.0;
string	ret_str_val	= "";

struct strin {
	string	a;
	string	name;
};

struct num {
	int	a;
	string	name;
};

struct fnum {
	double	a;
	string	name;
};

struct bvar {
	bool	a;
	string	name;
};

struct int_arr {
	int	a[MAX_ARR_SIZE];
	int	size;
	string	name;
};

struct str_arr {
	string	a[MAX_ARR_SIZE];
	int	size;
	string	name;
};

struct label_pos {
	string	name;
	int	pos;
};

struct macro_def {
	string	key;
	string	value;
};

struct gui_prop {
	string	id;
	string	kind;
	string	text;
	string	x;
	string	y;
	string	width;
	string	height;
	bool	visible;
	bool	enabled;
};

struct num	sreex[max];
struct strin	strex[max];
struct fnum	fsreex[max];
struct bvar	bsreex[max];
struct int_arr	iarr_ex[MAX_ARRAY];
struct str_arr	sarr_ex[MAX_ARRAY];
struct label_pos labels[MAX_LABELS];
struct macro_def macros[MAX_MACROS];
struct gui_prop	gui_items[max];

int	ggex	= 0;
int	sgex	= 0;
int	fgex	= 0;
int	bgex	= 0;
int	iagex	= 0;
int	sagex	= 0;
int	bggex	= 0;
int	label_cnt	= 0;
int	macro_cnt	= 0;
int	gui_cnt		= 0;
int	call_depth	= 0;

string	call_args[16];
int	call_argc	= 0;

int tot( int h, string com ) {
	for ( h++; com[h] != '\0' && com[h] != '\"'; h++ ) {
		if ( com[h] == '\\' && com[h + 1] != '\0' ) {
			h++;
		}
	}
	return(h);
}

int totr( int h ) {
	for (; h < g; h++ ) {
		for ( int i = 0; val[h][i] != '\0'; i++ ) {
			if ( val[h][i] == '\"' )
				return(h);
		}
	}
	return(h);
}

void sfws( const char *path, const char *in ) {
	FILE *fp;
	fp = fopen( path, "w" );
	if ( fp != NULL ) {
		fprintf( fp, "%s", in );
		fclose( fp );
	}
}

void sfwa( const char *path, const char *in ) {
	FILE *fp;
	fp = fopen( path, "a" );
	if ( fp != NULL ) {
		fprintf( fp, "%s", in );
		fclose( fp );
	}
}

void rununtilwn( string s, int &y ) {
	for (; y < g && val[y] != s; y++ ) {
	}
}

int numof( string d ) {
	int	q	= 0;
	int	sign	= 1;
	int	i	= 0;
	if ( d.size() == 0 )
		return(0);
	if ( d[0] == '-' ) {
		sign = -1;
		i = 1;
	} else if ( d[0] == '+' ) {
		i = 1;
	}
	for (; d[i] != '\0'; i++ ) {
		if ( d[i] >= '0' && d[i] <= '9' ) {
			q = q * 10 + (d[i] - '0');
		}
	}
	return(q * sign);
}

double fnumof( string d ) {
	double	q	= 0.0;
	double	frac	= 0.0;
	double	div	= 10.0;
	int	sign	= 1;
	int	i	= 0;
	bool	in_frac	= false;
	if ( d.size() == 0 )
		return(0.0);
	if ( d[0] == '-' ) {
		sign = -1;
		i = 1;
	} else if ( d[0] == '+' ) {
		i = 1;
	}
	for (; d[i] != '\0'; i++ ) {
		if ( d[i] == '.' ) {
			in_frac = true;
			continue;
		}
		if ( d[i] >= '0' && d[i] <= '9' ) {
			if ( !in_frac ) {
				q = q * 10.0 + (d[i] - '0');
			} else {
				frac += (d[i] - '0') / div;
				div *= 10.0;
			}
		}
	}
	return((q + frac) * sign);
}

string int_to_str( int v ) {
	stringstream ss;
	ss << v;
	return(ss.str());
}

string float_to_str( double v ) {
	stringstream ss;
	ss << v;
	return(ss.str());
}

int ipow( int base, int exp ) {
	if ( exp < 0 )
		return(0);
	int res = 1;
	for ( int i = 0; i < exp; i++ ) {
		res *= base;
	}
	return(res);
}

int igcd( int a, int b ) {
	a = as( a );
	b = as( b );
	while ( b != 0 ) {
		int t = a % b;
		a = b;
		b = t;
	}
	return(a);
}

int ilcm( int a, int b ) {
	if ( a == 0 || b == 0 )
		return(0);
	return(as( a / igcd( a, b ) * b ));
}

int ifact( int n ) {
	if ( n <= 1 )
		return(1);
	if ( n > 12 )
		n = 12;
	int res = 1;
	for ( int i = 2; i <= n; i++ ) {
		res *= i;
	}
	return(res);
}

int ifib( int n ) {
	if ( n <= 0 )
		return(0);
	if ( n == 1 || n == 2 )
		return(1);
	int a = 1;
	int b = 1;
	for ( int i = 3; i <= n; i++ ) {
		int c = a + b;
		a = b;
		b = c;
	}
	return(b);
}

int iclamp( int v, int lo, int hi ) {
	if ( v < lo )
		return(lo);
	if ( v > hi )
		return(hi);
	return(v);
}

string str_upper( string s ) {
	for ( size_t i = 0; i < s.size(); i++ ) {
		if ( s[i] >= 'a' && s[i] <= 'z' )
			s[i] = s[i] - 'a' + 'A';
	}
	return(s);
}

string str_lower( string s ) {
	for ( size_t i = 0; i < s.size(); i++ ) {
		if ( s[i] >= 'A' && s[i] <= 'Z' )
			s[i] = s[i] - 'A' + 'a';
	}
	return(s);
}

string str_reverse( string s ) {
	string r = "";
	for ( int i = (int)s.size() - 1; i >= 0; i-- ) {
		r += s[i];
	}
	return(r);
}

string str_trim( string s ) {
	size_t start = 0;
	while ( start < s.size() && (s[start] == ' ' || s[start] == '\t' || s[start] == '\n' || s[start] == '\r') ) {
		start++;
	}
	size_t end = s.size();
	while ( end > start && (s[end - 1] == ' ' || s[end - 1] == '\t' || s[end - 1] == '\n' || s[end - 1] == '\r') ) {
		end--;
	}
	return(s.substr( start, end - start ));
}

string str_replace_all( string s, string from, string to ) {
	if ( from.size() == 0 )
		return(s);
	size_t pos = 0;
	while ( (pos = s.find( from, pos )) != string::npos ) {
		s.replace( pos, from.size(), to );
		pos += to.size();
	}
	return(s);
}

string unquote( string s ) {
	if ( s.size() >= 2 && s[0] == '\"' && s[s.size() - 1] == '\"' ) {
		return(s.substr( 1, s.size() - 2 ));
	}
	return(s);
}

bool is_number_token( string s ) {
	if ( s.size() == 0 )
		return(false);
	size_t i = 0;
	if ( s[0] == '-' || s[0] == '+' ) {
		if ( s.size() == 1 )
			return(false);
		i = 1;
	}
	bool has_digit = false;
	for (; i < s.size(); i++ ) {
		if ( s[i] >= '0' && s[i] <= '9' ) {
			has_digit = true;
		} else if ( s[i] == '.' ) {
			continue;
		} else {
			return(false);
		}
	}
	return(has_digit);
}

void set_console_color( string fg, string bg ) {
#ifdef _WIN32
	(void)fg;
	(void)bg;
#else
	if ( fg == "reset" ) {
		cout << "\033[0m";
		return;
	}
	if ( fg == "red" ) cout << "\033[31m";
	else if ( fg == "green" ) cout << "\033[32m";
	else if ( fg == "yellow" ) cout << "\033[33m";
	else if ( fg == "blue" ) cout << "\033[34m";
	else if ( fg == "magenta" ) cout << "\033[35m";
	else if ( fg == "cyan" ) cout << "\033[36m";
	else if ( fg == "white" ) cout << "\033[37m";
	if ( bg == "red" ) cout << "\033[41m";
	else if ( bg == "green" ) cout << "\033[42m";
	else if ( bg == "yellow" ) cout << "\033[43m";
	else if ( bg == "blue" ) cout << "\033[44m";
	else if ( bg == "black" ) cout << "\033[40m";
#endif
}

void run( string name );
void rununtil( string s, int &j, struct num sre_in[] = NULL, int *gg_in = NULL, struct strin str_in[] = NULL, int *sg_in = NULL, struct fnum fsre_in[] = NULL, int *fg_in = NULL, struct bvar bsre_in[] = NULL, int *bg_in = NULL );

void add_gui_item( string kind, string id, string text, string x, string y, string wd, string ht ) {
	if ( gui_cnt < max ) {
		gui_items[gui_cnt].kind	= kind;
		gui_items[gui_cnt].id		= id;
		gui_items[gui_cnt].text		= text;
		gui_items[gui_cnt].x		= x;
		gui_items[gui_cnt].y		= y;
		gui_items[gui_cnt].width	= wd;
		gui_items[gui_cnt].height	= ht;
		gui_items[gui_cnt].visible	= true;
		gui_items[gui_cnt].enabled	= true;
		gui_cnt++;
	}
}

int create( int i ) {
	if ( val[i] == "button" ) {
		string a1 = val[i + 1]; string a2 = val[i + 2]; string a3 = val[i + 3]; string a4 = val[i + 4]; string a5 = val[i + 5];
		w += "button\n" + a1 + "\n" + a2 + "\n" + a3 + "\n" + a4 + "\n" + a5 + "\n";
		add_gui_item( "button", a1, a2, a3, a4, a5, "30" );
		return(i + 5);
	} else if ( val[i] == "textbox" ) {
		string a1 = val[i + 1]; string a2 = val[i + 2]; string a3 = val[i + 3]; string a4 = val[i + 4]; string a5 = val[i + 5];
		w += "textbox\n" + a1 + "\n" + a2 + "\n" + a3 + "\n" + a4 + "\n" + a5 + "\n";
		add_gui_item( "textbox", a1, a2, a3, a4, a5, "25" );
		return(i + 5);
	} else if ( val[i] == "label" ) {
		string a1 = val[i + 1]; string a2 = val[i + 2]; string a3 = val[i + 3]; string a4 = val[i + 4]; string a5 = val[i + 5];
		w += "label\n" + a1 + "\n" + a2 + "\n" + a3 + "\n" + a4 + "\n" + a5 + "\n";
		add_gui_item( "label", a1, a2, a3, a4, a5, "20" );
		return(i + 5);
	} else if ( val[i] == "form" ) {
		string a1 = val[i + 1]; string a2 = val[i + 2]; string a3 = val[i + 3]; string a4 = val[i + 4]; string a5 = val[i + 5];
		w += "form\n" + a1 + "\n" + a2 + "\n" + a3 + "\n" + a4 + "\n" + a5 + "\n";
		add_gui_item( "form", a1, a2, a3, a4, a5, a5 );
		return(i + 5);
	} else if ( val[i] == "checkbox" ) {
		string a1 = val[i + 1]; string a2 = val[i + 2]; string a3 = val[i + 3]; string a4 = val[i + 4]; string a5 = val[i + 5];
		w += "checkbox\n" + a1 + "\n" + a2 + "\n" + a3 + "\n" + a4 + "\n" + a5 + "\n";
		add_gui_item( "checkbox", a1, a2, a3, a4, a5, "20" );
		return(i + 5);
	} else if ( val[i] == "radio" ) {
		string a1 = val[i + 1]; string a2 = val[i + 2]; string a3 = val[i + 3]; string a4 = val[i + 4]; string a5 = val[i + 5];
		w += "radio\n" + a1 + "\n" + a2 + "\n" + a3 + "\n" + a4 + "\n" + a5 + "\n";
		add_gui_item( "radio", a1, a2, a3, a4, a5, "20" );
		return(i + 5);
	} else if ( val[i] == "listbox" ) {
		string a1 = val[i + 1]; string a2 = val[i + 2]; string a3 = val[i + 3]; string a4 = val[i + 4]; string a5 = val[i + 5];
		w += "listbox\n" + a1 + "\n" + a2 + "\n" + a3 + "\n" + a4 + "\n" + a5 + "\n";
		add_gui_item( "listbox", a1, a2, a3, a4, a5, "100" );
		return(i + 5);
	} else if ( val[i] == "combobox" ) {
		string a1 = val[i + 1]; string a2 = val[i + 2]; string a3 = val[i + 3]; string a4 = val[i + 4]; string a5 = val[i + 5];
		w += "combobox\n" + a1 + "\n" + a2 + "\n" + a3 + "\n" + a4 + "\n" + a5 + "\n";
		add_gui_item( "combobox", a1, a2, a3, a4, a5, "25" );
		return(i + 5);
	} else if ( val[i] == "progressbar" ) {
		string a1 = val[i + 1]; string a2 = val[i + 2]; string a3 = val[i + 3]; string a4 = val[i + 4]; string a5 = val[i + 5];
		w += "progressbar\n" + a1 + "\n" + a2 + "\n" + a3 + "\n" + a4 + "\n" + a5 + "\n";
		add_gui_item( "progressbar", a1, a2, a3, a4, a5, "20" );
		return(i + 5);
	} else if ( val[i] == "panel" ) {
		string a1 = val[i + 1]; string a2 = val[i + 2]; string a3 = val[i + 3]; string a4 = val[i + 4]; string a5 = val[i + 5];
		w += "panel\n" + a1 + "\n" + a2 + "\n" + a3 + "\n" + a4 + "\n" + a5 + "\n";
		add_gui_item( "panel", a1, a2, a3, a4, a5, a5 );
		return(i + 5);
	} else if ( val[i] == "menubar" ) {
		string a1 = val[i + 1]; string a2 = val[i + 2];
		w += "menubar\n" + a1 + "\n" + a2 + "\n";
		add_gui_item( "menubar", a1, a2, "0", "0", "0", "24" );
		return(i + 2);
	} else if ( val[i] == "menuitem" ) {
		string a1 = val[i + 1]; string a2 = val[i + 2]; string a3 = val[i + 3];
		w += "menuitem\n" + a1 + "\n" + a2 + "\n" + a3 + "\n";
		add_gui_item( "menuitem", a1, a2, a3, "0", "0", "20" );
		return(i + 3);
	} else if ( val[i] == "statusbar" ) {
		string a1 = val[i + 1]; string a2 = val[i + 2];
		w += "statusbar\n" + a1 + "\n" + a2 + "\n";
		add_gui_item( "statusbar", a1, a2, "0", "0", "0", "22" );
		return(i + 2);
	} else if ( val[i] == "picturebox" ) {
		string a1 = val[i + 1]; string a2 = val[i + 2]; string a3 = val[i + 3]; string a4 = val[i + 4]; string a5 = val[i + 5];
		w += "picturebox\n" + a1 + "\n" + a2 + "\n" + a3 + "\n" + a4 + "\n" + a5 + "\n";
		add_gui_item( "picturebox", a1, a2, a3, a4, a5, a5 );
		return(i + 5);
	} else if ( val[i] == "slider" ) {
		string a1 = val[i + 1]; string a2 = val[i + 2]; string a3 = val[i + 3]; string a4 = val[i + 4]; string a5 = val[i + 5];
		w += "slider\n" + a1 + "\n" + a2 + "\n" + a3 + "\n" + a4 + "\n" + a5 + "\n";
		add_gui_item( "slider", a1, a2, a3, a4, a5, "24" );
		return(i + 5);
	} else if ( val[i] == "redraw" ) {
		remove( "out.u" );
		w = "";
		gui_cnt = 0;
		return(i);
	} else {
		cout << "creatig window error:" << i << "(" + val[i] + "):error point" << endl;
		return(i);
	}
}

void gui_setprop( string id, string prop, string value ) {
	for ( int i = 0; i < gui_cnt; i++ ) {
		if ( gui_items[i].id == id ) {
			if ( prop == "text" ) gui_items[i].text = value;
			else if ( prop == "x" ) gui_items[i].x = value;
			else if ( prop == "y" ) gui_items[i].y = value;
			else if ( prop == "width" ) gui_items[i].width = value;
			else if ( prop == "height" ) gui_items[i].height = value;
			else if ( prop == "visible" ) gui_items[i].visible = (value == "true" || value == "1");
			else if ( prop == "enabled" ) gui_items[i].enabled = (value == "true" || value == "1");
			w += "setprop\n" + id + "\n" + prop + "\n" + value + "\n";
			sfws( "out.u", w.c_str() );
			return;
		}
	}
}

int findint( string name ) {
	for ( int u = 0; u < ggex; u++ ) {
		if ( sreex[u].name == name ) {
			return(sreex[u].a);
		}
	}
	return(0);
}

int findlocalint( string name, struct num sre[], int gg ) {
	if ( name == "$ret" ) return(ret_int_val);
	if ( name == "$argc" ) return(call_argc);
	if ( sre != NULL ) {
		for ( int u = 0; u < gg; u++ ) {
			if ( sre[u].name == name ) {
				return(sre[u].a);
			}
		}
	}
	return(findint( name ));
}

double findfloat( string name ) {
	for ( int u = 0; u < fgex; u++ ) {
		if ( fsreex[u].name == name ) {
			return(fsreex[u].a);
		}
	}
	return(0.0);
}

double findlocalfloat( string name, struct fnum fsre[], int fg ) {
	if ( name == "$fret" ) return(ret_float_val);
	if ( fsre != NULL ) {
		for ( int u = 0; u < fg; u++ ) {
			if ( fsre[u].name == name ) {
				return(fsre[u].a);
			}
		}
	}
	return(findfloat( name ));
}

bool findbool( string name ) {
	for ( int u = 0; u < bgex; u++ ) {
		if ( bsreex[u].name == name ) {
			return(bsreex[u].a);
		}
	}
	return(false);
}

bool findlocalbool( string name, struct bvar bsre[], int bg ) {
	if ( bsre != NULL ) {
		for ( int u = 0; u < bg; u++ ) {
			if ( bsre[u].name == name ) {
				return(bsre[u].a);
			}
		}
	}
	return(findbool( name ));
}

string findlocalstr( string name, struct strin str[], int sg, bool &found ) {
	found = false;
	if ( name == "$sret" ) {
		found = true;
		return(ret_str_val);
	}
	if ( name.size() == 5 && name.substr( 0, 4 ) == "$arg" && name[4] >= '0' && name[4] <= '9' ) {
		int idx = name[4] - '0';
		found = true;
		if ( idx < call_argc ) return(call_args[idx]);
		return("");
	}
	if ( str != NULL ) {
		for ( int u = 0; u < sg; u++ ) {
			if ( str[u].name == name ) {
				found = true;
				return(str[u].a);
			}
		}
	}
	for ( int u = 0; u < sgex; u++ ) {
		if ( strex[u].name == name ) {
			found = true;
			return(strex[u].a);
		}
	}
	return("");
}

int find_int_arr_idx( string name ) {
	for ( int i = 0; i < iagex; i++ ) {
		if ( iarr_ex[i].name == name )
			return(i);
	}
	return(-1);
}

int find_str_arr_idx( string name ) {
	for ( int i = 0; i < sagex; i++ ) {
		if ( sarr_ex[i].name == name )
			return(i);
	}
	return(-1);
}

int valof( int &d, struct num sre[] = NULL, int gg = 0 ) {
	int v = 0;
	if ( d >= g )
		return(0);
	if ( val[d] == "abs" ) {
		d++;
		return(as( valof( d, sre, gg ) ));
	}
	if ( val[d] == "rand" ) {
		d++;
		int mod = valof( d, sre, gg );
		if ( mod <= 0 ) mod = 100;
		return(rand() % mod);
	}
	if ( val[d] == "pow" ) {
		d++;
		int b = valof( d, sre, gg );
		d++;
		int e = valof( d, sre, gg );
		return(ipow( b, e ));
	}
	if ( val[d] == "sqrt" ) {
		d++;
		int x = valof( d, sre, gg );
		if ( x < 0 ) return(0);
		return((int)sqrt( (double)x ));
	}
	if ( val[d] == "max" ) {
		d++;
		int a = valof( d, sre, gg );
		d++;
		int b = valof( d, sre, gg );
		return(a > b ? a : b);
	}
	if ( val[d] == "min" ) {
		d++;
		int a = valof( d, sre, gg );
		d++;
		int b = valof( d, sre, gg );
		return(a < b ? a : b);
	}
	if ( val[d] == "gcd" ) {
		d++;
		int a = valof( d, sre, gg );
		d++;
		int b = valof( d, sre, gg );
		return(igcd( a, b ));
	}
	if ( val[d] == "lcm" ) {
		d++;
		int a = valof( d, sre, gg );
		d++;
		int b = valof( d, sre, gg );
		return(ilcm( a, b ));
	}
	if ( val[d] == "fact" ) {
		d++;
		int n = valof( d, sre, gg );
		return(ifact( n ));
	}
	if ( val[d] == "fib" ) {
		d++;
		int n = valof( d, sre, gg );
		return(ifib( n ));
	}
	if ( val[d] == "clamp" ) {
		d++;
		int x = valof( d, sre, gg );
		d++;
		int lo = valof( d, sre, gg );
		d++;
		int hi = valof( d, sre, gg );
		return(iclamp( x, lo, hi ));
	}
	if ( val[d] == "time" ) {
		return((int)time( NULL ));
	}
	if ( val[d] == "(" ) {
		d++;
		v = valof( d, sre, gg );
		d++;
		for (; d < g && val[d] != ")"; ) {
			if ( val[d] == "+" ) {
				d++;
				v += valof( d, sre, gg );
				d++;
			} else if ( val[d] == "-" ) {
				d++;
				v -= valof( d, sre, gg );
				d++;
			} else if ( val[d] == "*" ) {
				d++;
				v *= valof( d, sre, gg );
				d++;
			} else if ( val[d] == "/" ) {
				d++;
				int rhs = valof( d, sre, gg );
				if ( rhs != 0 ) v /= rhs;
				d++;
			} else if ( val[d] == "%" ) {
				d++;
				int rhs = valof( d, sre, gg );
				if ( rhs != 0 ) v %= rhs;
				d++;
			} else if ( val[d] == "&" ) {
				d++;
				v &= valof( d, sre, gg );
				d++;
			} else if ( val[d] == "|" ) {
				d++;
				v |= valof( d, sre, gg );
				d++;
			} else if ( val[d] == "^" ) {
				d++;
				v ^= valof( d, sre, gg );
				d++;
			} else if ( val[d] == "<<" ) {
				d++;
				v <<= valof( d, sre, gg );
				d++;
			} else if ( val[d] == ">>" ) {
				d++;
				v >>= valof( d, sre, gg );
				d++;
			} else {
				d++;
			}
		}
		return(v);
	}
	// Check array access: name [ idx ]
	if ( d + 3 < g && val[d + 1] == "[" ) {
		int aidx = find_int_arr_idx( val[d] );
		if ( aidx != -1 ) {
			d += 2;
			int idx = valof( d, sre, gg );
			d++; // skip ']'
			if ( idx >= 0 && idx < iarr_ex[aidx].size ) {
				return(iarr_ex[aidx].a[idx]);
			}
			return(0);
		}
	}
	if ( val[d] == "true" ) {
		return(1);
	}
	if ( val[d] == "false" ) {
		return(0);
	}
	if ( is_number_token( val[d] ) ) {
		return(numof( val[d] ));
	}
	return(findlocalint( val[d], sre, gg ));
}

double fvalof( int &d, struct num sre[] = NULL, int gg = 0, struct fnum fsre[] = NULL, int fg = 0 ) {
	double v = 0.0;
	if ( d >= g )
		return(0.0);
	if ( val[d] == "fabs" || val[d] == "abs" ) {
		d++;
		return(fas( fvalof( d, sre, gg, fsre, fg ) ));
	}
	if ( val[d] == "sin" ) {
		d++;
		return(sin( fvalof( d, sre, gg, fsre, fg ) ));
	}
	if ( val[d] == "cos" ) {
		d++;
		return(cos( fvalof( d, sre, gg, fsre, fg ) ));
	}
	if ( val[d] == "tan" ) {
		d++;
		return(tan( fvalof( d, sre, gg, fsre, fg ) ));
	}
	if ( val[d] == "sqrt" ) {
		d++;
		double x = fvalof( d, sre, gg, fsre, fg );
		if ( x < 0.0 ) return(0.0);
		return(sqrt( x ));
	}
	if ( val[d] == "floor" ) {
		d++;
		return(floor( fvalof( d, sre, gg, fsre, fg ) ));
	}
	if ( val[d] == "ceil" ) {
		d++;
		return(ceil( fvalof( d, sre, gg, fsre, fg ) ));
	}
	if ( val[d] == "round" ) {
		d++;
		return(floor( fvalof( d, sre, gg, fsre, fg ) + 0.5 ));
	}
	if ( val[d] == "(" ) {
		d++;
		v = fvalof( d, sre, gg, fsre, fg );
		d++;
		for (; d < g && val[d] != ")"; ) {
			if ( val[d] == "+" ) {
				d++;
				v += fvalof( d, sre, gg, fsre, fg );
				d++;
			} else if ( val[d] == "-" ) {
				d++;
				v -= fvalof( d, sre, gg, fsre, fg );
				d++;
			} else if ( val[d] == "*" ) {
				d++;
				v *= fvalof( d, sre, gg, fsre, fg );
				d++;
			} else if ( val[d] == "/" ) {
				d++;
				double rhs = fvalof( d, sre, gg, fsre, fg );
				if ( rhs != 0.0 ) v /= rhs;
				d++;
			} else {
				d++;
			}
		}
		return(v);
	}
	if ( is_number_token( val[d] ) ) {
		return(fnumof( val[d] ));
	}
	// Check float var first, then int var
	if ( fsre != NULL ) {
		for ( int u = 0; u < fg; u++ ) {
			if ( fsre[u].name == val[d] )
				return(fsre[u].a);
		}
	}
	for ( int u = 0; u < fgex; u++ ) {
		if ( fsreex[u].name == val[d] )
			return(fsreex[u].a);
	}
	return((double)findlocalint( val[d], sre, gg ));
}

string svalof( int &d, struct num sre[] = NULL, int gg = 0, struct strin str[] = NULL, int sg = 0 ) {
	if ( d >= g )
		return("");
	if ( val[d][0] == '\"' ) {
		return(unquote( val[d] ));
	}
	if ( d + 3 < g && val[d + 1] == "[" ) {
		int aidx = find_str_arr_idx( val[d] );
		if ( aidx != -1 ) {
			d += 2;
			int idx = valof( d, sre, gg );
			d++; // skip ']'
			if ( idx >= 0 && idx < sarr_ex[aidx].size ) {
				return(sarr_ex[aidx].a[idx]);
			}
			return("");
		}
	}
	bool found = false;
	string s = findlocalstr( val[d], str, sg, found );
	if ( found )
		return(s);
	return(val[d]);
}

string apply_macro( string tok ) {
	for ( int i = 0; i < macro_cnt; i++ ) {
		if ( macros[i].key == tok )
			return(macros[i].value);
	}
	return(tok);
}

void sfrs_file( string tt, int include_depth ) {
	if ( include_depth > 16 ) {
		cout << "error: include depth too deep (" << tt << ")" << endl;
		return;
	}
	ifstream	myfile( tt.c_str() );
	string		temp;
	if ( !myfile.is_open() ) {
		cout << "failed to open file: " << tt << endl;
		if ( include_depth == 0 ) exit( 0 );
		return;
	}
	int	lineno		= 0;
	bool	in_block_cmt	= false;
	while ( getline( myfile, temp ) ) {
		lineno++;
		string trimmed = str_trim( temp );
		if ( trimmed.substr( 0, 8 ) == "#include" ) {
			size_t q1 = trimmed.find( '\"' );
			size_t q2 = trimmed.rfind( '\"' );
			if ( q1 != string::npos && q2 != string::npos && q2 > q1 ) {
				string inc_file = trimmed.substr( q1 + 1, q2 - q1 - 1 );
				sfrs_file( inc_file, include_depth + 1 );
			}
			continue;
		}
		if ( trimmed.substr( 0, 7 ) == "#define" ) {
			stringstream ss( trimmed.substr( 7 ) );
			string k, v;
			if ( ss >> k >> v ) {
				if ( macro_cnt < MAX_MACROS ) {
					macros[macro_cnt].key	= k;
					macros[macro_cnt].value	= v;
					macro_cnt++;
				}
			}
			continue;
		}
		string cleaned = "";
		bool inq = false;
		for ( size_t k = 0; k < temp.size(); k++ ) {
			if ( in_block_cmt ) {
				if ( k + 1 < temp.size() && temp[k] == '*' && temp[k + 1] == '/' ) {
					in_block_cmt = false;
					k++;
				}
				continue;
			}
			if ( temp[k] == '\"' ) {
				inq = !inq;
				cleaned += temp[k];
				continue;
			}
			if ( !inq && k + 1 < temp.size() && temp[k] == '/' && temp[k + 1] == '/' ) {
				break;
			}
			if ( !inq && k + 1 < temp.size() && temp[k] == '/' && temp[k + 1] == '*' ) {
				in_block_cmt = true;
				k++;
				continue;
			}
			cleaned += temp[k];
		}
		cleaned += " ";
		string tok = "";
		for ( size_t r = 0; r < cleaned.size(); r++ ) {
			if ( cleaned[r] == '\"' ) {
				if ( tok != "" ) {
					if ( g < MAX_TOKENS ) {
						val[g]		= apply_macro( tok );
						val_line[g]	= lineno;
						g++;
					}
					tok = "";
				}
				int endq = tot( (int)r, cleaned );
				if ( g < MAX_TOKENS ) {
					val[g]		= cleaned.substr( r, endq - r + 1 );
					val_line[g]	= lineno;
					g++;
				}
				r = endq;
				continue;
			}
			if ( cleaned[r] == ' ' || cleaned[r] == '\n' || cleaned[r] == '\t' || cleaned[r] == '\r' ) {
				if ( tok != "" ) {
					if ( g < MAX_TOKENS ) {
						val[g]		= apply_macro( tok );
						val_line[g]	= lineno;
						g++;
					}
					tok = "";
				}
			} else {
				tok += cleaned[r];
			}
		}
		if ( tok != "" ) {
			if ( g < MAX_TOKENS ) {
				val[g]		= apply_macro( tok );
				val_line[g]	= lineno;
				g++;
			}
		}
	}
	myfile.close();
}

void sfrs( string tt ) {
	g		= 0;
	y		= 0;
	label_cnt	= 0;
	macro_cnt	= 0;
	sfrs_file( tt, 0 );
	for ( int i = 0; i < g; i++ ) {
		if ( val[i] == "{" || val[i] == "}" || val[i] == "(" || val[i] == ")" )
			y++;
		if ( val[i] == "label" && i + 1 < g ) {
			if ( label_cnt < MAX_LABELS ) {
				labels[label_cnt].name	= val[i + 1];
				labels[label_cnt].pos	= i + 2;
				label_cnt++;
			}
		}
	}
	if ( debug_mode ) {
		cout << "[debug] loaded " << g << " tokens, " << label_cnt << " labels." << endl;
	}
}

bool check_syntax() {
	int brace_depth	= 0;
	int paren_depth	= 0;
	int brack_depth	= 0;
	bool ok		= true;
	for ( int i = 0; i < g; i++ ) {
		if ( val[i] == "{" ) brace_depth++;
		else if ( val[i] == "}" ) {
			brace_depth--;
			if ( brace_depth < 0 ) {
				cout << "syntax error at line " << val_line[i] << ": unexpected '}'" << endl;
				ok = false;
				brace_depth = 0;
			}
		} else if ( val[i] == "(" ) paren_depth++;
		else if ( val[i] == ")" ) {
			paren_depth--;
			if ( paren_depth < 0 ) {
				cout << "syntax error at line " << val_line[i] << ": unexpected ')'" << endl;
				ok = false;
				paren_depth = 0;
			}
		} else if ( val[i] == "[" ) brack_depth++;
		else if ( val[i] == "]" ) {
			brack_depth--;
			if ( brack_depth < 0 ) {
				cout << "syntax error at line " << val_line[i] << ": unexpected ']'" << endl;
				ok = false;
				brack_depth = 0;
			}
		}
	}
	if ( brace_depth != 0 ) {
		cout << "syntax error: unclosed '{' (depth=" << brace_depth << ")" << endl;
		ok = false;
	}
	if ( paren_depth != 0 ) {
		cout << "syntax error: unclosed '(' (depth=" << paren_depth << ")" << endl;
		ok = false;
	}
	if ( brack_depth != 0 ) {
		cout << "syntax error: unclosed '[' (depth=" << brack_depth << ")" << endl;
		ok = false;
	}
	return(ok);
}

void dump_tokens() {
	cout << "=== TOKENS (" << g << ") ===" << endl;
	for ( int i = 0; i < g; i++ ) {
		cout << "[" << i << " L" << val_line[i] << "] " << val[i] << endl;
	}
}

void cr( string name ) {
	for ( int i = 0; i < g; i++ ) {
		if ( val[i] == "newcreate" && i + 1 < g && val[i + 1] == name ) {
			for ( int u = i + 2; u < g && val[u] != "finish"; u++ ) {
				u = create( u );
			}
			sfws( "out.u", w.c_str() );
			system( "GUI.exe" );
		}
	}
}

bool eval_single_cond( int &u, struct num sre[], int gg, struct strin str[], int sg, struct fnum fsre[], int fg, struct bvar bsre[], int bg ) {
	if ( val[u] == "!" ) {
		u++;
		return(!eval_single_cond( u, sre, gg, str, sg, fsre, fg, bsre, bg ));
	}
	if ( val[u] == "true" ) {
		u++;
		return(true);
	}
	if ( val[u] == "false" ) {
		u++;
		return(false);
	}
	// check string comparison
	if ( u + 2 < g && (val[u + 1] == "==" || val[u + 1] == "!=") ) {
		bool is_str_cmp = (val[u][0] == '\"' || val[u + 2][0] == '\"');
		if ( !is_str_cmp ) {
			bool f1 = false;
			findlocalstr( val[u], str, sg, f1 );
			if ( f1 ) is_str_cmp = true;
		}
		if ( is_str_cmp ) {
			string ls = svalof( u, sre, gg, str, sg );
			string op = val[u + 1];
			u += 2;
			string rs = svalof( u, sre, gg, str, sg );
			u++;
			if ( op == "==" ) return(ls == rs);
			return(ls != rs);
		}
	}
	if ( u + 2 < g && (val[u + 1] == "<" || val[u + 1] == ">" || val[u + 1] == "<=" || val[u + 1] == ">=" || val[u + 1] == "==" || val[u + 1] == "!=") ) {
		int l = valof( u, sre, gg );
		string op = val[u + 1];
		u += 2;
		int r = valof( u, sre, gg );
		u++;
		if ( op == "<" ) return(l < r);
		if ( op == ">" ) return(l > r);
		if ( op == "<=" ) return(l <= r);
		if ( op == ">=" ) return(l >= r);
		if ( op == "==" ) return(l == r);
		return(l != r);
	}
	// bool variable or non-zero int
	bool bv = findlocalbool( val[u], bsre, bg );
	if ( bv ) {
		u++;
		return(true);
	}
	int v = valof( u, sre, gg );
	u++;
	return(v != 0);
}

bool returnb( int &i, int u, struct num sre[] = NULL, int gg = 0, struct strin str[] = NULL, int sg = 0, struct fnum fsre[] = NULL, int fg = 0, struct bvar bsre[] = NULL, int bg = 0 ) {
	if ( val[u] == "(" )
		u++;
	bool res = eval_single_cond( u, sre, gg, str, sg, fsre, fg, bsre, bg );
	while ( u < g && val[u] != ")" ) {
		if ( val[u] == "&&" ) {
			u++;
			bool rhs = eval_single_cond( u, sre, gg, str, sg, fsre, fg, bsre, bg );
			res = (res && rhs);
		} else if ( val[u] == "||" ) {
			u++;
			bool rhs = eval_single_cond( u, sre, gg, str, sg, fsre, fg, bsre, bg );
			res = (res || rhs);
		} else {
			u++;
		}
	}
	i = u;
	return(res);
}

void skipuntil( string a, int &j ) {
	int depth = 0;
	while ( j < g ) {
		if ( val[j] == "{" ) depth++;
		else if ( val[j] == "}" ) {
			depth--;
			if ( depth <= 0 && a == "}" ) return;
		}
		if ( depth == 0 && val[j] == a ) return;
		j++;
	}
	return;
}

bool set_int_var( string name, int value, struct num sre[], int gg ) {
	for ( int u = 0; u < gg; u++ ) {
		if ( sre[u].name == name ) {
			sre[u].a = value;
			return(true);
		}
	}
	for ( int u = 0; u < ggex; u++ ) {
		if ( sreex[u].name == name ) {
			sreex[u].a = value;
			return(true);
		}
	}
	return(false);
}

bool set_float_var( string name, double value, struct fnum fsre[], int fg ) {
	for ( int u = 0; u < fg; u++ ) {
		if ( fsre[u].name == name ) {
			fsre[u].a = value;
			return(true);
		}
	}
	for ( int u = 0; u < fgex; u++ ) {
		if ( fsreex[u].name == name ) {
			fsreex[u].a = value;
			return(true);
		}
	}
	return(false);
}

bool set_str_var( string name, string value, struct strin str[], int sg ) {
	for ( int u = 0; u < sg; u++ ) {
		if ( str[u].name == name ) {
			str[u].a = value;
			return(true);
		}
	}
	for ( int u = 0; u < sgex; u++ ) {
		if ( strex[u].name == name ) {
			strex[u].a = value;
			return(true);
		}
	}
	return(false);
}

bool set_bool_var( string name, bool value, struct bvar bsre[], int bg ) {
	for ( int u = 0; u < bg; u++ ) {
		if ( bsre[u].name == name ) {
			bsre[u].a = value;
			return(true);
		}
	}
	for ( int u = 0; u < bgex; u++ ) {
		if ( bsreex[u].name == name ) {
			bsreex[u].a = value;
			return(true);
		}
	}
	return(false);
}

void rununtil( string s, int &j, struct num sre_in[], int *gg_in, struct strin str_in[], int *sg_in, struct fnum fsre_in[], int *fg_in, struct bvar bsre_in[], int *bg_in ) {
	struct num	sre_buf[max];
	struct strin	str_buf[max];
	struct fnum	fsre_buf[max];
	struct bvar	bsre_buf[max];
	int		gg_buf	= 0;
	int		sg_buf	= 0;
	int		fg_buf	= 0;
	int		bg_buf	= 0;

	struct num	*sre	= (sre_in != NULL) ? sre_in : sre_buf;
	struct strin	*str	= (str_in != NULL) ? str_in : str_buf;
	struct fnum	*fsre	= (fsre_in != NULL) ? fsre_in : fsre_buf;
	struct bvar	*bsre	= (bsre_in != NULL) ? bsre_in : bsre_buf;
	int		&gg	= (gg_in != NULL) ? *gg_in : gg_buf;
	int		&sg	= (sg_in != NULL) ? *sg_in : sg_buf;
	int		&fg	= (fg_in != NULL) ? *fg_in : fg_buf;
	int		&bg	= (bg_in != NULL) ? *bg_in : bg_buf;

	int		bgg	= 0;
	bool		lastif	= false;

	for (; j < g && val[j] != s; j++ ) {
		for ( int i = j; i < g && val[i] != "return"; i++ ) {
			if ( break_flag || continue_flag || return_flag ) {
				j = i;
				return;
			}
			if ( val[i] == s ) {
				j = i;
				return;
			}
			if ( val[i] == "{" || val[i] == "}" || val[i] == ";" )
				continue;

			if ( debug_mode ) {
				cout << "[trace L" << val_line[i] << "] tok=" << val[i] << endl;
			}

			if ( val[i] == "int" ) {
				i++;
				if ( i >= g ) return;
				bool dup = false;
				for ( int ji = 0; ji < gg; ji++ ) {
					if ( sre[ji].name == val[i] ) {
						cout << "error in word (" + val[i] + "),redim of the int." << endl;
						dup = true;
						break;
					}
				}
				if ( !dup && gg < max ) {
					sre[gg].a	= 0;
					sre[gg].name	= val[i];
					if ( i + 2 < g && val[i + 1] == "=" ) {
						string vname = val[i];
						i += 2;
						sre[gg].a = valof( i, sre, gg );
					}
					gg++;
				}
				bgg = (gg > sg) ? gg : sg;
			} else if ( val[i] == "float" ) {
				i++;
				if ( i >= g ) return;
				bool dup = false;
				for ( int ji = 0; ji < fg; ji++ ) {
					if ( fsre[ji].name == val[i] ) {
						cout << "error in word (" + val[i] + "),redim of the float." << endl;
						dup = true;
						break;
					}
				}
				if ( !dup && fg < max ) {
					fsre[fg].a	= 0.0;
					fsre[fg].name	= val[i];
					if ( i + 2 < g && val[i + 1] == "=" ) {
						i += 2;
						fsre[fg].a = fvalof( i, sre, gg, fsre, fg );
					}
					fg++;
				}
			} else if ( val[i] == "bool" ) {
				i++;
				if ( i >= g ) return;
				bool dup = false;
				for ( int ji = 0; ji < bg; ji++ ) {
					if ( bsre[ji].name == val[i] ) {
						dup = true;
						break;
					}
				}
				if ( !dup && bg < max ) {
					bsre[bg].a	= false;
					bsre[bg].name	= val[i];
					if ( i + 2 < g && val[i + 1] == "=" ) {
						i += 2;
						bsre[bg].a = (val[i] == "true" || val[i] == "1");
					}
					bg++;
				}
			} else if ( val[i] == "string" ) {
				i++;
				if ( i >= g ) return;
				bool dup = false;
				for ( int ji = 0; ji < sg; ji++ ) {
					if ( str[ji].name == val[i] ) {
						cout << "error in word (" + val[i] + "),redim of the string." << endl;
						dup = true;
						break;
					}
				}
				if ( !dup && sg < max ) {
					str[sg].a	= "";
					str[sg].name	= val[i];
					if ( i + 2 < g && val[i + 1] == "=" ) {
						i += 2;
						str[sg].a = svalof( i, sre, gg, str, sg );
					}
					sg++;
				}
				bgg = (gg > sg) ? gg : sg;
			} else if ( val[i] == "ex_int" ) {
				i++;
				if ( i >= g ) return;
				bool dup = false;
				for ( int ji = 0; ji < ggex; ji++ ) {
					if ( sreex[ji].name == val[i] ) {
						cout << "error in word (" + val[i] + "),redim of the int." << endl;
						dup = true;
						break;
					}
				}
				if ( !dup && ggex < max ) {
					sreex[ggex].a		= 0;
					sreex[ggex].name	= val[i];
					ggex++;
				}
				bggex = (ggex > sgex) ? ggex : sgex;
			} else if ( val[i] == "ex_float" ) {
				i++;
				if ( i >= g ) return;
				bool dup = false;
				for ( int ji = 0; ji < fgex; ji++ ) {
					if ( fsreex[ji].name == val[i] ) {
						dup = true;
						break;
					}
				}
				if ( !dup && fgex < max ) {
					fsreex[fgex].a		= 0.0;
					fsreex[fgex].name	= val[i];
					fgex++;
				}
			} else if ( val[i] == "ex_bool" ) {
				i++;
				if ( i >= g ) return;
				bool dup = false;
				for ( int ji = 0; ji < bgex; ji++ ) {
					if ( bsreex[ji].name == val[i] ) {
						dup = true;
						break;
					}
				}
				if ( !dup && bgex < max ) {
					bsreex[bgex].a		= false;
					bsreex[bgex].name	= val[i];
					bgex++;
				}
			} else if ( val[i] == "ex_string" ) {
				i++;
				if ( i >= g ) return;
				bool dup = false;
				for ( int ji = 0; ji < sgex; ji++ ) {
					if ( strex[ji].name == val[i] ) {
						cout << "error in word (" + val[i] + "),redim of the string." << endl;
						dup = true;
						break;
					}
				}
				if ( !dup && sgex < max ) {
					strex[sgex].a		= "";
					strex[sgex].name	= val[i];
					sgex++;
				}
				bggex = (ggex > sgex) ? ggex : sgex;
			} else if ( val[i] == "int_arr" ) {
				i++;
				if ( i + 1 < g && iagex < MAX_ARRAY ) {
					string aname = val[i++];
					int sz = valof( i, sre, gg );
					if ( sz < 1 ) sz = 1;
					if ( sz > MAX_ARR_SIZE ) sz = MAX_ARR_SIZE;
					iarr_ex[iagex].name = aname;
					iarr_ex[iagex].size = sz;
					for ( int k = 0; k < sz; k++ ) iarr_ex[iagex].a[k] = 0;
					iagex++;
				}
			} else if ( val[i] == "str_arr" ) {
				i++;
				if ( i + 1 < g && sagex < MAX_ARRAY ) {
					string aname = val[i++];
					int sz = valof( i, sre, gg );
					if ( sz < 1 ) sz = 1;
					if ( sz > MAX_ARR_SIZE ) sz = MAX_ARR_SIZE;
					sarr_ex[sagex].name = aname;
					sarr_ex[sagex].size = sz;
					for ( int k = 0; k < sz; k++ ) sarr_ex[sagex].a[k] = "";
					sagex++;
				}
			} else if ( val[i] == "run" ) {
				run( val[++i] );
			} else if ( val[i] == "call" ) {
				i++;
				string fn = val[i++];
				call_argc = 0;
				while ( i < g && val[i] != ";" && val[i] != "->" && call_argc < 16 ) {
					call_args[call_argc++] = svalof( i, sre, gg, str, sg );
					i++;
				}
				string ret_target = "";
				if ( i < g && val[i] == "->" && i + 1 < g ) {
					ret_target = val[i + 1];
					i++;
				}
				run( fn );
				if ( ret_target != "" ) {
					if ( !set_int_var( ret_target, ret_int_val, sre, gg ) ) {
						set_str_var( ret_target, ret_str_val, str, sg );
					}
				}
			} else if ( val[i] == "ret" ) {
				i++;
				if ( i < g ) {
					if ( val[i][0] == '\"' ) {
						ret_str_val = unquote( val[i] );
					} else {
						bool fs = false;
						string sv = findlocalstr( val[i], str, sg, fs );
						if ( fs ) {
							ret_str_val = sv;
						} else {
							ret_int_val = valof( i, sre, gg );
						}
					}
				}
				return_flag = true;
				j = i;
				return;
			} else if ( val[i] == "break" ) {
				break_flag = true;
				j = i;
				return;
			} else if ( val[i] == "continue" ) {
				continue_flag = true;
				j = i;
				return;
			} else if ( val[i] == "label" ) {
				i++;
			} else if ( val[i] == "goto" ) {
				i++;
				string lname = val[i];
				for ( int k = 0; k < label_cnt; k++ ) {
					if ( labels[k].name == lname ) {
						i = labels[k].pos - 1;
						break;
					}
				}
			} else if ( val[i] == "sleep" ) {
				i++;
				int ms = valof( i, sre, gg );
				if ( ms > 0 ) Sleep( ms );
			} else if ( val[i] == "exit" ) {
				exit( 0 );
			} else if ( val[i] == "color" ) {
				string fg_c = val[++i];
				string bg_c = val[++i];
				set_console_color( fg_c, bg_c );
			} else if ( val[i] == "sys.cls" ) {
#ifdef _WIN32
				system( "cls" );
#else
				system( "clear" );
#endif
			} else if ( val[i] == "sys.pause" ) {
#ifdef _WIN32
				system( "pause" );
#else
				cout << "Press Enter to continue..." << endl;
				cin.get();
#endif
			} else if ( val[i] == "sys.time" ) {
				i++;
				set_int_var( val[i], (int)time( NULL ), sre, gg );
			} else if ( val[i] == "sys.cmd" ) {
				i++;
				string cmd = svalof( i, sre, gg, str, sg );
				system( cmd.c_str() );
			} else if ( val[i] == "sys.env" ) {
				i++;
				string ename = svalof( i, sre, gg, str, sg );
				i++;
				string target = val[i];
				const char *ev = getenv( ename.c_str() );
				set_str_var( target, ev != NULL ? string( ev ) : "", str, sg );
			} else if ( val[i] == "file.write" ) {
				i++;
				string path = svalof( i, sre, gg, str, sg );
				i++;
				string text = svalof( i, sre, gg, str, sg );
				sfws( path.c_str(), text.c_str() );
			} else if ( val[i] == "file.append" ) {
				i++;
				string path = svalof( i, sre, gg, str, sg );
				i++;
				string text = svalof( i, sre, gg, str, sg );
				sfwa( path.c_str(), text.c_str() );
			} else if ( val[i] == "file.read" ) {
				i++;
				string path = svalof( i, sre, gg, str, sg );
				i++;
				string target = val[i];
				ifstream fin( path.c_str() );
				string all = "", line;
				if ( fin.is_open() ) {
					while ( getline( fin, line ) ) {
						all += line + "\n";
					}
					fin.close();
				}
				set_str_var( target, all, str, sg );
			} else if ( val[i] == "file.exists" ) {
				i++;
				string path = svalof( i, sre, gg, str, sg );
				i++;
				string target = val[i];
				ifstream fin( path.c_str() );
				int ex = fin.is_open() ? 1 : 0;
				if ( fin.is_open() ) fin.close();
				set_int_var( target, ex, sre, gg );
			} else if ( val[i] == "file.remove" ) {
				i++;
				string path = svalof( i, sre, gg, str, sg );
				remove( path.c_str() );
			} else if ( val[i] == "str.len" ) {
				i++;
				string src = svalof( i, sre, gg, str, sg );
				i++;
				set_int_var( val[i], (int)src.size(), sre, gg );
			} else if ( val[i] == "str.upper" ) {
				i++;
				string src = svalof( i, sre, gg, str, sg );
				i++;
				set_str_var( val[i], str_upper( src ), str, sg );
			} else if ( val[i] == "str.lower" ) {
				i++;
				string src = svalof( i, sre, gg, str, sg );
				i++;
				set_str_var( val[i], str_lower( src ), str, sg );
			} else if ( val[i] == "str.rev" ) {
				i++;
				string src = svalof( i, sre, gg, str, sg );
				i++;
				set_str_var( val[i], str_reverse( src ), str, sg );
			} else if ( val[i] == "str.trim" ) {
				i++;
				string src = svalof( i, sre, gg, str, sg );
				i++;
				set_str_var( val[i], str_trim( src ), str, sg );
			} else if ( val[i] == "str.add" ) {
				i++;
				string s1 = svalof( i, sre, gg, str, sg );
				i++;
				string s2 = svalof( i, sre, gg, str, sg );
				i++;
				set_str_var( val[i], s1 + s2, str, sg );
			} else if ( val[i] == "str.sub" ) {
				i++;
				string src = svalof( i, sre, gg, str, sg );
				i++;
				int pos = valof( i, sre, gg );
				i++;
				int len = valof( i, sre, gg );
				i++;
				string out = "";
				if ( pos >= 0 && pos < (int)src.size() && len > 0 ) {
					out = src.substr( pos, len );
				}
				set_str_var( val[i], out, str, sg );
			} else if ( val[i] == "str.find" ) {
				i++;
				string src = svalof( i, sre, gg, str, sg );
				i++;
				string pat = svalof( i, sre, gg, str, sg );
				i++;
				size_t p = src.find( pat );
				set_int_var( val[i], p == string::npos ? -1 : (int)p, sre, gg );
			} else if ( val[i] == "str.cmp" ) {
				i++;
				string s1 = svalof( i, sre, gg, str, sg );
				i++;
				string s2 = svalof( i, sre, gg, str, sg );
				i++;
				set_int_var( val[i], s1 == s2 ? 0 : (s1 < s2 ? -1 : 1), sre, gg );
			} else if ( val[i] == "str.replace" ) {
				i++;
				string src = svalof( i, sre, gg, str, sg );
				i++;
				string from = svalof( i, sre, gg, str, sg );
				i++;
				string to = svalof( i, sre, gg, str, sg );
				i++;
				set_str_var( val[i], str_replace_all( src, from, to ), str, sg );
			} else if ( val[i] == "str.toint" ) {
				i++;
				string src = svalof( i, sre, gg, str, sg );
				i++;
				set_int_var( val[i], numof( src ), sre, gg );
			} else if ( val[i] == "int.tostr" ) {
				i++;
				int v = valof( i, sre, gg );
				i++;
				set_str_var( val[i], int_to_str( v ), str, sg );
			} else if ( val[i] == "gui.create" ) {
				i++;
				cr( val[i] );
			} else if ( val[i] == "gui.setprop" ) {
				i++;
				string id = svalof( i, sre, gg, str, sg );
				i++;
				string prop = svalof( i, sre, gg, str, sg );
				i++;
				string v = svalof( i, sre, gg, str, sg );
				gui_setprop( id, prop, v );
			} else if ( val[i] == "gui.show" ) {
				i++;
				gui_setprop( val[i], "visible", "true" );
			} else if ( val[i] == "gui.hide" ) {
				i++;
				gui_setprop( val[i], "visible", "false" );
			} else if ( val[i] == "dialog.msg" ) {
				i++;
				string title = svalof( i, sre, gg, str, sg );
				i++;
				string msg = svalof( i, sre, gg, str, sg );
				cout << "[" << title << "] " << msg << endl;
			} else if ( i + 4 < g && val[i + 1] == "[" ) {
				// Array assignment: arr [ idx ] = val
				string aname = val[i];
				int ia = find_int_arr_idx( aname );
				int sa = find_str_arr_idx( aname );
				i += 2;
				int idx = valof( i, sre, gg );
				rununtilwn( "]", i );
				i++; // move to operator
				string op = val[i++];
				if ( ia != -1 ) {
					int rhs = valof( i, sre, gg );
					if ( idx >= 0 && idx < iarr_ex[ia].size ) {
						if ( op == "=" ) iarr_ex[ia].a[idx] = rhs;
						else if ( op == "+=" ) iarr_ex[ia].a[idx] += rhs;
						else if ( op == "-=" ) iarr_ex[ia].a[idx] -= rhs;
						else if ( op == "*=" ) iarr_ex[ia].a[idx] *= rhs;
						else if ( op == "/=" && rhs != 0 ) iarr_ex[ia].a[idx] /= rhs;
					}
				} else if ( sa != -1 ) {
					string rhs = svalof( i, sre, gg, str, sg );
					if ( idx >= 0 && idx < sarr_ex[sa].size ) {
						if ( op == "=" ) sarr_ex[sa].a[idx] = rhs;
						else if ( op == "+=" ) sarr_ex[sa].a[idx] += rhs;
					}
				}
			} else if ( i + 2 < g && val[i + 1] == "=" ) {
				string vname = val[i];
				if ( val[i + 2][0] == '\"' ) {
					set_str_var( vname, unquote( val[i + 2] ), str, sg );
					i += 2;
				} else if ( val[i + 2] == "true" || val[i + 2] == "false" ) {
					bool bv = (val[i + 2] == "true");
					if ( !set_bool_var( vname, bv, bsre, bg ) ) {
						set_int_var( vname, bv ? 1 : 0, sre, gg );
					}
					i += 2;
				} else {
					bool is_flt = false;
					for ( int u = 0; u < fg; u++ ) {
						if ( fsre[u].name == vname ) {
							i += 2;
							fsre[u].a = fvalof( i, sre, gg, fsre, fg );
							is_flt = true;
							break;
						}
					}
					if ( !is_flt ) {
						for ( int u = 0; u < fgex; u++ ) {
							if ( fsreex[u].name == vname ) {
								i += 2;
								fsreex[u].a = fvalof( i, sre, gg, fsre, fg );
								is_flt = true;
								break;
							}
						}
					}
					if ( !is_flt ) {
						bool is_s = false;
						for ( int ie = 0; ie < sg; ie++ ) {
							if ( str[ie].name == vname ) {
								i += 2;
								str[ie].a = svalof( i, sre, gg, str, sg );
								is_s = true;
								break;
							}
						}
						if ( !is_s ) {
							for ( int ie = 0; ie < sgex; ie++ ) {
								if ( strex[ie].name == vname ) {
									i += 2;
									strex[ie].a = svalof( i, sre, gg, str, sg );
									is_s = true;
									break;
								}
							}
						}
						if ( !is_s ) {
							i += 2;
							int v = valof( i, sre, gg );
							set_int_var( vname, v, sre, gg );
						}
					}
				}
			} else if ( i + 2 < g && val[i + 1] == "+=" ) {
				string vname = val[i];
				if ( val[i + 2][0] == '\"' ) {
					bool fs = false;
					string cur = findlocalstr( vname, str, sg, fs );
					set_str_var( vname, cur + unquote( val[i + 2] ), str, sg );
					i += 2;
				} else {
					bool is_flt = false;
					for ( int u = 0; u < fg; u++ ) {
						if ( fsre[u].name == vname ) {
							i += 2;
							fsre[u].a += fvalof( i, sre, gg, fsre, fg );
							is_flt = true;
							break;
						}
					}
					if ( !is_flt ) {
						i += 2;
						int rhs = valof( i, sre, gg );
						set_int_var( vname, findlocalint( vname, sre, gg ) + rhs, sre, gg );
					}
				}
			} else if ( i + 2 < g && val[i + 1] == "-=" ) {
				string vname = val[i];
				i += 2;
				int rhs = valof( i, sre, gg );
				set_int_var( vname, findlocalint( vname, sre, gg ) - rhs, sre, gg );
			} else if ( i + 2 < g && val[i + 1] == "*=" ) {
				string vname = val[i];
				i += 2;
				int rhs = valof( i, sre, gg );
				set_int_var( vname, findlocalint( vname, sre, gg ) * rhs, sre, gg );
			} else if ( i + 2 < g && val[i + 1] == "/=" ) {
				string vname = val[i];
				i += 2;
				int rhs = valof( i, sre, gg );
				if ( rhs != 0 )
					set_int_var( vname, findlocalint( vname, sre, gg ) / rhs, sre, gg );
			} else if ( i + 2 < g && val[i + 1] == "%=" ) {
				string vname = val[i];
				i += 2;
				int rhs = valof( i, sre, gg );
				if ( rhs != 0 )
					set_int_var( vname, findlocalint( vname, sre, gg ) % rhs, sre, gg );
			} else if ( val[i] == "if" ) {
				i++;
				lastif = returnb( i, i, sre, gg, str, sg, fsre, fg, bsre, bg );
				if ( lastif != true ) {
					i++;
					skipuntil( "}", i );
				}
			} else if ( val[i] == "else" ) {
				if ( lastif == true ) {
					i++;
					if ( i < g && val[i] == "if" ) {
						skipuntil( "}", i );
					} else {
						skipuntil( "}", i );
					}
				} else if ( i + 1 < g && val[i + 1] == "if" ) {
					i += 2;
					lastif = returnb( i, i, sre, gg, str, sg, fsre, fg, bsre, bg );
					if ( lastif != true ) {
						i++;
						skipuntil( "}", i );
					}
				}
			} else if ( val[i] == "for" || val[i] == "while" ) {
				i++;
				int cond = i;
				for (; returnb( i, cond, sre, gg, str, sg, fsre, fg, bsre, bg ) == true; ) {
					int u = i;
					rununtilwn( "{", u );
					u++;
					rununtil( "}", u, sre, &gg, str, &sg, fsre, &fg, bsre, &bg );
					if ( break_flag ) {
						break_flag = false;
						break;
					}
					if ( continue_flag ) {
						continue_flag = false;
					}
					if ( return_flag ) {
						j = i;
						return;
					}
					i = cond;
				}
				rununtilwn( "{", i );
				skipuntil( "}", i );
			} else if ( val[i] == "repeat" ) {
				i++;
				int times = valof( i, sre, gg );
				rununtilwn( "{", i );
				int body_start = i + 1;
				for ( int rep = 0; rep < times; rep++ ) {
					int u = body_start;
					rununtil( "}", u, sre, &gg, str, &sg, fsre, &fg, bsre, &bg );
					if ( break_flag ) {
						break_flag = false;
						break;
					}
					if ( continue_flag ) {
						continue_flag = false;
					}
					if ( return_flag ) {
						j = i;
						return;
					}
				}
				skipuntil( "}", i );
			} else if ( val[i] == "switch" ) {
				i++;
				int sw_val = valof( i, sre, gg );
				rununtilwn( "{", i );
				int sw_end = i;
				skipuntil( "}", sw_end );
				i++;
				bool matched = false;
				while ( i < sw_end ) {
					if ( val[i] == "case" ) {
						i++;
						int cval = valof( i, sre, gg );
						if ( cval == sw_val ) {
							matched = true;
							rununtilwn( "{", i );
							i++;
							rununtil( "}", i, sre, &gg, str, &sg, fsre, &fg, bsre, &bg );
							break;
						} else {
							rununtilwn( "{", i );
							skipuntil( "}", i );
							i++;
						}
					} else if ( val[i] == "default" ) {
						if ( !matched ) {
							rununtilwn( "{", i );
							i++;
							rununtil( "}", i, sre, &gg, str, &sg, fsre, &fg, bsre, &bg );
						}
						break;
					} else {
						i++;
					}
				}
				i = sw_end;
			} else if ( val[i] == "print" ) {
				i++;
				for (; i < g && val[i] != ";"; i++ ) {
					if ( val[i] == "," ) {
						continue;
					} else if ( val[i][0] != '\"' ) {
						int kind = 0;
						string sval = "";
						double fval = 0.0;
						bool bval = false;
						bool fstr = false;
						sval = findlocalstr( val[i], str, sg, fstr );
						if ( fstr ) {
							kind = 2;
						}
						if ( kind == 0 ) {
							for ( int ii = 0; ii < fg; ii++ ) {
								if ( fsre[ii].name == val[i] ) {
									kind = 4;
									fval = fsre[ii].a;
									break;
								}
							}
						}
						if ( kind == 0 ) {
							for ( int ii = 0; ii < fgex; ii++ ) {
								if ( fsreex[ii].name == val[i] ) {
									kind = 4;
									fval = fsreex[ii].a;
									break;
								}
							}
						}
						if ( kind == 0 ) {
							for ( int ii = 0; ii < bg; ii++ ) {
								if ( bsre[ii].name == val[i] ) {
									kind = 5;
									bval = bsre[ii].a;
									break;
								}
							}
						}
						if ( kind == 0 ) {
							for ( int ii = 0; ii < bgex; ii++ ) {
								if ( bsreex[ii].name == val[i] ) {
									kind = 5;
									bval = bsreex[ii].a;
									break;
								}
							}
						}
						if ( kind == 0 && i + 3 < g && val[i + 1] == "[" ) {
							if ( find_str_arr_idx( val[i] ) != -1 ) {
								cout << svalof( i, sre, gg, str, sg );
								continue;
							}
						}
						if ( kind == 2 ) {
							cout << sval;
						} else if ( kind == 4 ) {
							cout << fval;
						} else if ( kind == 5 ) {
							cout << (bval ? "true" : "false");
						} else {
							bool is_int_expr = false;
							for ( int ii = 0; ii < gg; ii++ ) if ( sre[ii].name == val[i] ) is_int_expr = true;
							for ( int ii = 0; ii < ggex; ii++ ) if ( sreex[ii].name == val[i] ) is_int_expr = true;
							if ( is_int_expr || val[i] == "(" || val[i] == "abs" || val[i] == "rand" || val[i] == "pow" || val[i] == "sqrt" || val[i] == "max" || val[i] == "min" || val[i] == "gcd" || val[i] == "lcm" || val[i] == "fact" || val[i] == "fib" || val[i] == "clamp" || val[i] == "time" || val[i] == "$ret" || val[i] == "$argc" || is_number_token( val[i] ) || (i + 3 < g && val[i + 1] == "[" && find_int_arr_idx( val[i] ) != -1) ) {
								cout << valof( i, sre, gg );
							} else {
								cout << "error in word " << i << "(" << val[i] << ")" << ":string(or int) was no be found." << endl;
							}
						}
					} else {
						for ( int k = 1; val[i][k] != '\"' && val[i][k] != '\0'; k++ ) {
							if ( val[i][k] == '\\' ) {
								if ( val[i][k + 1] == 'n' ) {
									k++;
									putchar('\n');
								} else if ( val[i][k + 1] == 't' ) {
									k++;
									putchar('\t');
								} else if ( val[i][k + 1] == 'c' ) {
									k++;
#ifdef _WIN32
									system("cls");
#else
									system("clear");
#endif
								} else if ( val[i][k + 1] == 'b' ) {
									k++;
									putchar('\b');
								} else if ( val[i][k + 1] == '\\' ) {
									k++;
									putchar('\\');
								} else {
									cout << "in string (" + val[i] + ") word used failed";
								}
							} else {
								putchar( val[i][k] );
							}
						}
					}
				}
			} else if ( val[i] == "wi" ) {
				i++;
				for (; i < g && val[i] != ";"; i++ ) {
					if ( val[i] == "," ) {
						continue;
					} else if ( val[i][0] != '\"' ) {
						bool aa = true;
						for ( int ii = 0; ii < sg; ii++ ) {
							if ( str[ii].name == val[i] ) {
								cin >> str[ii].a;
								aa = false;
								break;
							}
						}
						if ( aa ) {
							for ( int ii = 0; ii < gg; ii++ ) {
								if ( sre[ii].name == val[i] ) {
									cin >> sre[ii].a;
									aa = false;
									break;
								}
							}
						}
						if ( aa ) {
							for ( int ii = 0; ii < fg; ii++ ) {
								if ( fsre[ii].name == val[i] ) {
									cin >> fsre[ii].a;
									aa = false;
									break;
								}
							}
						}
						if ( aa ) {
							for ( int ii = 0; ii < sgex; ii++ ) {
								if ( strex[ii].name == val[i] ) {
									cin >> strex[ii].a;
									aa = false;
									break;
								}
							}
						}
						if ( aa ) {
							for ( int ii = 0; ii < ggex; ii++ ) {
								if ( sreex[ii].name == val[i] ) {
									cin >> sreex[ii].a;
									aa = false;
									break;
								}
							}
						}
						if ( aa ) {
							for ( int ii = 0; ii < fgex; ii++ ) {
								if ( fsreex[ii].name == val[i] ) {
									cin >> fsreex[ii].a;
									aa = false;
									break;
								}
							}
						}
						if ( aa == true && val[i] != "}" && val[i] != "{" )
							cout << "error in word " << i << "(" << val[i] << ")" << ":string(or int) was no be found." << endl;
					}
				}
			} else if ( val[i] != "}" && val[i] != "{" ) {
				cout << "error in word " << i << "(" << val[i] << ")" << ":word with no mean" << endl;
			}
		}
		return;
	}
}

void *isevent( void* ) {
	string h[max];
	for (;; Sleep( 300 ) ) {
		int		cnt = 0;
		ifstream	myfile( "event.vo" );
		if ( myfile.is_open() ) {
			while ( cnt < max && getline( myfile, h[cnt] ) ) {
				cnt++;
			}
			myfile.close();
			remove( "event.vo" );
			for ( int k = 0; k < cnt; k++ ) {
				if ( h[k] != "" ) {
					run( h[k] );
				}
			}
		}
	}
	return(NULL);
}

void run( string name ) {
	if ( call_depth >= MAX_CALL_DEPTH ) {
		cout << "error: stack overflow calling '" << name << "'" << endl;
		return;
	}
	if ( name == "create" ) {
		for ( int i = 0; i < g; i++ ) {
			if ( val[i] == "create" ) {
				for ( int u = i + 1; u < g && val[u] != "finish"; u++ ) {
					u = create( u );
				}
				sfws( "out.u", w.c_str() );
				return;
			}
		}
		return;
	}
	for ( int i = 0; i < g; i++ ) {
		if ( val[i] == name && (i == 0 || (val[i - 1] != "run" && val[i - 1] != "call")) ) {
			int start = i + 1;
			if ( start < g && val[start] == "{" ) start++;
			call_depth++;
			return_flag = false;
			rununtil( "return", start );
			return_flag = false;
			call_depth--;
			return;
		}
	}
}

void clean( void ) {
	remove( "event.vo" );
}

void* tr1( void* ) {
	run( "create" );
	run( "main" );
	clean();
	exit( 0 );
}

void print_help() {
	cout << "sre programming language interpreter v1.2" << endl;
	cout << "usage: sre [options] [file.alp]" << endl;
	cout << "options:" << endl;
	cout << "  --help      show help" << endl;
	cout << "  --version   show version" << endl;
	cout << "  --tokens    print lexer tokens" << endl;
	cout << "  --check     syntax check only" << endl;
	cout << "  --debug     enable trace output" << endl;
	cout << "  --repl      interactive mode" << endl;
}

void run_repl() {
	cout << "sre interactive repl (type 'exit' to quit)" << endl;
	string line;
	while ( true ) {
		cout << "sre> ";
		if ( !getline( cin, line ) ) break;
		if ( line == "exit" || line == "quit" ) break;
		if ( str_trim( line ) == "" ) continue;
		string wrapped = "main {\n" + line + "\nreturn\n}\n";
		sfws( ".repl_tmp.alp", wrapped.c_str() );
		sfrs( ".repl_tmp.alp" );
		run( "main" );
		remove( ".repl_tmp.alp" );
	}
}

int main( int argc, char *argv[] ) {
	srand( (unsigned int)time( NULL ) );
	string	filename	= "example.alp";
	bool	show_tokens	= false;
	bool	check_only	= false;
	bool	repl_mode	= false;

	for ( int i = 1; i < argc; i++ ) {
		string arg = argv[i];
		if ( arg == "--help" || arg == "-h" ) {
			print_help();
			return(0);
		} else if ( arg == "--version" || arg == "-v" ) {
			cout << "sre 1.2 (2018)" << endl;
			return(0);
		} else if ( arg == "--tokens" ) {
			show_tokens = true;
		} else if ( arg == "--check" ) {
			check_only = true;
		} else if ( arg == "--debug" ) {
			debug_mode = true;
		} else if ( arg == "--repl" ) {
			repl_mode = true;
		} else {
			filename = arg;
		}
	}

	if ( repl_mode ) {
		run_repl();
		return(0);
	}

	sfrs( filename );
	if ( show_tokens ) {
		dump_tokens();
	}
	if ( !check_syntax() ) {
		return(1);
	}
	if ( check_only ) {
		cout << "syntax ok (" << g << " tokens)" << endl;
		return(0);
	}

	pthread_t	ttt;
	pthread_t	pdd;
	pthread_create( &ttt, NULL, tr1, NULL );
	pthread_create( &pdd, NULL, isevent, NULL );
	pthread_exit( NULL );
}
