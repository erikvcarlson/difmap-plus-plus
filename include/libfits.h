#ifndef fits_h
#define fits_h

#include <limits.h>

#define FITSLEN (23040/CHAR_BIT)  /* The number of chars per FITS record */

/* Enumerate header types. Each enumerator must be a unique power of two */

typedef enum {
  F_ANY=0,       /* Any type (used only as selection wildcard) */
  F_UNKNOWN=1,   /* Un-recognised HDU extension type */
  F_PRIMARY=2,   /* Primary header */
  F_IMAGE=4,     /* IUE IMAGE extension */
  F_TABLE=8,     /* ASCII table extension */
  F_BINTAB=16    /* Binary table extension */
} Hdutype;

/* Enumerated BITPIX values signaling FITS data types */

typedef enum {
  B_CHAR=8,    /* 8-bit int */
  B_16INT=16,  /* 16 bit IEEE int */
  B_32INT=32,  /* 32 bit IEEE int */
  B_FLOAT=-32, /* 32 bit IEEE floating point */
  B_DBLE=-64   /* 64 bit IEEE double precision */
} Bitpix;

/* Enumerate HDU instantiation status */
 
typedef enum {
  HDU_DESCR,    /* The HDU is currently only a descriptor */
  HDU_HEADER,   /* The HDU file header is being written */
  HDU_DATA,     /* The HDU data-segment is being written */
  HDU_INFILE    /* The HDU is completely specified in its file. */
} Hdustate;

/* Define the members of the Header-Data-Unit base class */

#define HDUBase \
  Hdutype type;     /* Type of HDU described in FITS header */\
  Bitpix bitpix;    /* BITPIX (bits per data pixel) */\
  int naxis;        /* Number of dimensions specified in header */\
  int *dims;        /* Dynamic array of 'naxis' dimensions */\
  int groups;       /* If true - random groups are present */\
  int pcount;       /* Parameter count */\
  int gcount;       /* Group count */\
  int nrec;         /* Number of records in the HDU */\
  int headrec;      /* Start record of header */\
  int datarec;      /* Start record of data */\
  int wnxtline;     /* Next header line to be written */\
  int nextline;     /* Next header line to be read */\
  int endline;      /* Line of END keyword or -1 if not yet known */\
  int pad;          /* The character to be used to pad the data-segment */\
  long grpsize;     /* Number of FITS bytes per group */\
  short complete;   /* True if the descriptor has been fully initialized */\
  Hdustate state;   /* File readiness state enumeration */\
  char *extname;    /* Extension name. */\
  int extver;       /* Extension version number */\
  int extlevel;     /* Extension level in hierachical structure */\
  struct Hdu *next; /* Next HDU in FITS file */

typedef struct Hdu { /* HDU Base-class descriptor */
  HDUBase
} Hdu;

#ifndef recio_h
struct Recio;
#endif

/* The FITS file descriptor */

typedef struct Fits {
  struct Recio *rec;/* Record I/O class object descriptor */
  char *name;       /* Name of FITS file */
  int readonly;     /* True if file has been opened without write access */
  int pedantic;     /* If true be pedantic provide extra warnings */
  int aips;         /* If true write AIPS versions of standard names */
  int modified;     /* True if the data in 'buff' has been modified */
  int complete;     /* True unless the last HDU is incompletely written */
                    /* This is only 0 between add_Hdu() and end_data() */
  int pad;          /* Padding char for records >= nullrec */
  long recnum;      /* Number of current record in buffer 'buff' */
  long nullrec;     /* Index of first un-written record in fits file */
  struct Hdu *hdu;  /* Linked list of Header-Data-Unit descriptors */
  unsigned char buff[FITSLEN]; /* FITS I/O buffer */
} Fits;

/* Enumerate the types retrievable from FITS tables */

typedef enum {
  DAT_NON,   /* void - unknown */
  DAT_SHT,   /* (short) */
  DAT_INT,   /* (int) */
  DAT_LNG,   /* (long) */
  DAT_FLT,   /* (float) */
  DAT_DBL,   /* (double) */
  DAT_CHR,   /* (char) */
  DAT_BYT,   /* (unsigned char) representation of byte. */
  DAT_BIT,   /* (unsigned char) bit array */
  DAT_LOG,   /* (char) representation of FITS logical 'T' or 'F' */
  DAT_SCMP,  /* (float)[2] representation of complex number */
  DAT_DCMP,  /* (double)[2] representation of complex number */
  DAT_COM,   /* (char *) Comment value eg HISTORY or COMMENT keyword values */
  DAT_STR    /* (char *) Terminated string */
} Fittype;

/* Define a magic value to denote that no null value has been defined */

#define NONULL 918273L

/* Define the type used for flag arrays */

typedef char Fitsflag;

/* Public functions for handling HDUs */

Hdu *find_hdu(struct Fits *fits, Hdutype type, char *extname, int extver,
	      Hdu *prev);

Hdu *new_image(Bitpix bitpix, int naxis, int *dims, char *extname, int extver,
	       int extlevel);

Hdu *new_primary(Bitpix bitpix, int naxis, int *dims, int groups, int pcount,
		 int gcount);

Hdu *new_asctab(int width, int nrow, char *extname, int extver, int extlevel,
		int tfields);

Hdu *new_bintab(int nrow, char *extname, int extver, int extlevel, int tfields,
		long heapsize);

int setaxis(Hdu *hdu, int axis, char *ctype, double crpix, double crval,
	    double cdelt, double crota);

int setgroup(Hdu *hdu, int ipar, char *ptype, double pscal, double pzero);

int setimage(Hdu *hdu, double bscale, double bzero, char *bunit, long blank,
	     double datamin, double datamax);

int setprim(Hdu *hdu, char *origin, char *date_obs, char *telescop,
	    char *instrume, char *observer, char *object, char *author,
	    char *referenc, double equinox);

int setafield(Hdu *hdu, int icol, int tbcol, double tscal, double tzero,
	      char *tform, char *tnull, char *ttype, char *tunit);

int setbfield(Hdu *hdu, int icol, double tscal, double tzero,
	      char *tform, long tnull, char *ttype, char *tunit, char *tdisp,
	      char *tdim);

Hdu *del_Hdu(Hdu *hdu);

int add_Hdu(struct Fits *fits, Hdu *hdu);

int end_header(Fits *fits, Hdu *hdu);
int end_data(Fits *fits, Hdu *hdu);

Hdu *dup_Hdu(struct Fits *afits, Hdu *ahdu, struct Fits *bfits);

Hdu *copy_Hdu(Hdu *hdu);


/* Public FITS functions */

Fits *new_Fits(const char *name, int isold, int readonly, int pedantic,
	       int aips);
Fits *del_Fits(Fits *fits);

char *typename(Fittype type);
char *fitsstr(const char *str);

#endif
#ifndef thdu_h
#define thdu_h

#ifndef fits_h
#include "fits.h"
#endif

/* Define the derived members that all table types share */

#define TABBase \
  int tfields;     /* Number of table fields per row */

/* Generic table descriptor */

typedef struct {
  HDUBase
  TABBase
} Thdu;

/* Generic table accessor functions */

#define COL_DIMFN(n) int (n)(Fits *fits, Thdu *thdu, int icol, int irow)
#define COL_TYPEFN(n) Fittype (n)(Thdu *thdu, int icol)
#define COL_VALFN(n) long (n)(Fits *fits, Thdu *thdu, int icol, int irow, \
 Fittype type, int doscale, Fitsflag *flags, int first, int ndata, void *data)
#define COL_SETFN(n) long (n)(Fits *fits, Thdu *thdu, int icol, int irow, \
 Fittype type, int doscale, Fitsflag *flags, int first, int ndata, void *data)
#define COL_FINDFN(n) int (n)(Thdu *thdu, char *ttype, int fixlen)
#define COL_NAMEFN(n) char *(n)(Thdu *thdu, int icol)

Thdu *find_table(Fits *fits, char *extname, int extver, Hdu *prev);
int setdim(Fits *fits, Thdu *thdu, int icol, int irow, int ndata);
int numrow(Thdu *thdu);
int numcol(Thdu *thdu);
int iscolvar(Thdu *thdu, int icol);

COL_FINDFN(find_column);
COL_DIMFN(col_dim);
COL_TYPEFN(col_type);
COL_VALFN(rcolumn);
COL_NAMEFN(col_name);
COL_SETFN(wcolumn);

/* Define a virtual symbol table structure to hold pointers to */
/* table-specific versions of the above functions */

typedef struct {
  COL_VALFN(*valfn);    /* A function to retrieve a column entry value */
  COL_FINDFN(*findfn);  /* A function to seek out columns by name */
  COL_TYPEFN(*typefn);  /* A function to return the data-type of a column */
  COL_DIMFN(*dimfn);    /* A function to return the dimension of a column */
  COL_NAMEFN(*namefn);  /* A function to return the name of a column */
  COL_SETFN(*setfn);    /* A function to set the value of a column entry */
} Tabfn;

#endif
#ifndef phdu_h
#define phdu_h

#ifndef fits_h
#include "fits.h"
#endif

/* Define a primary-header axis descriptor */

typedef struct {
  char *ctype;
  double crpix;
  double crval;
  double cdelt;
  double crota;
} Imaxis;

/* Define a primary-header group parameter descriptor */

typedef struct {
  char *ptype;
  double pscal;
  double pzero;
} Gpar;

/* Primary and IUE-IMAGE header descriptor. */

typedef struct PHdu {
  HDUBase
  char *origin;
  char *date_obs;
  char *telescop;
  char *instrume;
  char *observer;
  char *object;
  char *author;
  char *referenc;
  double equinox;
  double bscale;
  double bzero;
  char *bunit;
  long blank;
  Imaxis *axes;    /* Array of axis descriptors (CTYPE,CRPIX,CRVAL...) */
  Gpar *pars;      /* Array of group parameter descriptors (PTYPE,PSCAL...) */
  double datamax;
  double datamin;
  long imsize;     /* Number of elements per group image-array */
} Phdu;

Phdu *find_image(Fits *fits, char *extname, int extver, Hdu *prev);

int find_axis(Phdu *phdu, const char *ctype, int fixlen, int start);
char *axis_name(Phdu *phdu, int axis);
Imaxis *get_axis(Phdu *phdu, int axis);

int find_gpar(Phdu *phdu, const char *ptype, int fixlen, int start);
char *gpar_name(Phdu *phdu, int ipar);
Gpar *get_gpar(Phdu *phdu, int ipar);

long rgroup(Fits *fits, Phdu *phdu, long igroup, long start, long nobj,
	       Fittype type, int doscale, Fitsflag *flags, void *data);
long wgroup(Fits *fits, Phdu *phdu, long igroup, long start, long nobj,
	    Fittype type, int doscale, Fitsflag *flags, void *data);
long rimage(Fits *fits, Phdu *phdu, long igroup, long start, long nobj,
	       Fittype type, int doscale, Fitsflag *flags, void *data);
long wimage(Fits *fits, Phdu *phdu, long igroup, long start, long nobj,
	       Fittype type, int doscale, Fitsflag *flags, void *data);

#endif
#ifndef fitkey_h
#define fitkey_h

/* FITS keyword value pair descriptor */

typedef struct Fitkey {
  char name[9];     /* Keyword name (Use "" for wildcard when reading) */
  int extn;         /* Postfixed keyword extension number (0 = no extension) */
  int keyid;        /* Use to enumerate keyword ID. */
  Fittype type;     /* Type of value required/received */
  void *value;      /* Pointer to keyword value */
  char *comment;    /* Header comment */
} Fitkey;

/* Macros for extracting values from the Fitkey value field */

#define KEYINT(a)  *((int *)(a).value)
#define KEYBOOL(a)  *((char *)(a).value)
#define KEYSTR(a)  ((char *)(a).value)
#define KEYFLT(a)  *((float *)(a).value)
#define KEYDBL(a)  *((double *)(a).value)
#define KEYCMP(a)  ((float *)(a).value)

/* Union for holding keyword values */

typedef union {
  double dval;   /* Double precision */
  float fval;    /* Float */
  int ival;      /* Integer */
  float cval[2]; /* Complex */
  char sval[81]; /* String */
  char bval;     /* Boolean ('T' or 'F') */
} Keyval;

typedef enum {   /* Return enumeration from key-value reading functions */
  KEY_FOUND=0,   /* Keyword matches one of those given */
  KEY_EOH,       /* No more header lines in header */
  KEY_UNKNOWN,   /* No match with given keywords */
  KEY_BAD_VALUE, /* Invalid value given to keyword */
  KEY_IO_ERROR   /* Error reading file */
} Keystat;

typedef enum {  /* Search request enumeration */
  NO_SEEK=0,    /* No search - return the next key in the header */
  EOH_SEEK,     /* Search up to the end of header (EOH) if necessary */
  LOOP_SEEK     /* If not found before EOH re-search from start of header */
} Seektype;

Keystat get_key(Fits *fits, Hdu *hdu, char *match, Fittype type,
		Seektype doseek, Fitkey *key);
Keystat next_key(Fits *fits, Hdu *hdu, Fitkey *keys, int nkey, Seektype doseek,
	     Fitkey *key);
Keystat read_key(Fits *fits, Hdu *hdu, Fitkey *keys, int nkey, Fitkey *key);

int putkey(Fits *fits, Hdu *hdu, Fitkey *key);

int wintkey(Fits *fits, Hdu *hdu, char *name, int extn, int value, char *comment);
int wfltkey(Fits *fits, Hdu *hdu, char *name, int extn, double value, char *comment);
int wlogkey(Fits *fits, Hdu *hdu, char *name, int extn, char value, char *comment);
int wcmpkey(Fits *fits, Hdu *hdu, char *name, int extn, float *value, char *comment);
int wstrkey(Fits *fits, Hdu *hdu, char *name, int extn, char *value, char *comment);
int wcomkey(Fits *fits, Hdu *hdu, char *name, int extn, char *value, char *comment);
int wvoidkey(Fits *fits, Hdu *hdu, char *name, int extn, char *comment);

#define end_hline(hdu)  (hdu)->endline
#define what_hline(hdu) (hdu)->nextline
int new_hline(Hdu *hdu, int iline);

#endif
