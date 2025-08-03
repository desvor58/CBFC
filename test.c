/*******************
 * tests from Desvor
 * variables
 *******************/

// char  -64 - 63
// short/int -16384 - 16383

short a = 6;

if (a) {
    short b = 5;
    _cbfc_trap;
}