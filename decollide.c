#include "config.h"
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#include "cstring.h"
#include "markdown.h"
#include "amalloc.h"

typedef STRING(Cstring*) HeaderPile;

typedef int (* stfu)(const void *, const void *);

/* find out how many headers exist in this Paragraph tree, and
 * return an array of them.
 */
static void
gather_headers(Paragraph *current, HeaderPile *headers)
{
    Paragraph *content;

    for ( content = current; content; content = content->next ) {
	if ( content->down )
	    gather_headers(content->down, headers);
	if ( content->typ == HDR && content->text && S(content->label) )
	    EXPAND(*headers) = &(content->label);
    }
}

/* compare two Cstrings
 */
static int
Cstrpcmp(Cstring *a, Cstring *b)
{

    if ( a == b ) return 0;
    
    if ( a == NULL ) return -1;
    if ( b == NULL ) return 1;

    if ( S(*a) != S(*b) )
	return S(*a) < S(*b) ? -1 : 1;

    return strncmp(T(*a), T(*b), S(*a));
}


/* compare to pointed at Cstrings
 */
static int
Cstrppcmp(Cstring **a, Cstring **b)
{

    if ( a == b ) return 0;
    if ( a == NULL) return -1;
    if ( b == NULL) return 1;

    return Cstrpcmp(*a,*b);
}


/* check for duplicate headers
 */
static int
there_are_duplicates(HeaderPile *headers)
{
    int i;
    Cstring **found;
    

    if ( !headers )
	return 1;	/* no headerpile?  This counts as a duplicate */
    
    /* sort the headerpile, then walk it, checking for duplicates as we go */
    qsort(T(*headers), S(*headers), sizeof(Cstring*), (stfu)Cstrppcmp);

    for ( i=0; i < S(*headers); i++ ) {
	if ( (found = bsearch((T(*headers)+i), T(*headers), S(*headers), sizeof(Cstring*), (stfu)Cstrppcmp)) == NULL )
	    return 1;	/* can't find an element in the pile;  This, too, counts as a duplicate */

	if ( found != &T(*headers)[i] )
	    return 1;	/* found a match that is not the header we were looking for; definitely a duplicate! */
	    
	/* check adjacent elements to see if they are the same */
	if ( (i > 0) && (Cstrpcmp(T(*headers)[i-1], T(*headers)[i]) == 0) )
	    return 1;	/* previous one in the pile is the same; also definitely a duplicate */

	if ( (i < S(*headers)-1) && (Cstrpcmp(T(*headers)[i+1], T(*headers)[i]) == 0) )
	    return 1;	/* next one in the pile is the same; you guessed it! */
    }
    return 0;	/* obviously */
}


/* decollide all the labelled headers
 */
static void
decollide(Paragraph *current)
{
    HeaderPile headers;
    int i;

    CREATE(headers);

    gather_headers(current, &headers);

    if ( there_are_duplicates(&headers) ) {
	/* to dedup the headers, append a numeric extension to each label; the header pile
	 * is pointers to the actual Cstrings, so we can just modify them via those pointers
	  */
    
	/* approximation for the number of base 10 digits in an integer
	 * 8 bits in a byte, so 8/the number of bits in an octal digit
	 * is a little bit more than what we need
	 */
#define DIGITS_IN_INT	(int)(1+((sizeof(int) * 8) / 3))

	for ( i=0; i < S(headers); i++ ) {
	    Cstring *current = T(headers)[i];
	    char to_append[DIGITS_IN_INT+2];

	    snprintf(to_append, DIGITS_IN_INT+2, "_%d", i);

	    RESERVE(*current, strlen(to_append)+1);
	    S(*current)--;	/* shrink the size of the label to exclude the terminating null */
	    SUFFIX(*current, to_append, strlen(to_append)+1);
				/* a terminating null exists on the to_append string, thus the +1 */
	}
    }
    DELETE(headers);
}


/* assign unique names to all of the headers (with MKD_TOC; hand assigned
 * labels aren't examined)
 */
void
__mkd_decollide(ParagraphRoot *f)
{
    decollide(T(*f));
}
