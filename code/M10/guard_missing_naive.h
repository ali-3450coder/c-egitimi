/* guard_missing_naive.h - NAIF: include guard YOK. Bu header'i tek bir
 * translation unit icinde iki kez include etmek, preprocessor'un 'struct
 * gadget'i iki kez yapistirmasina neden olur -> "redefinition of struct
 * gadget". Iste tam da bu yuzden her header'in bir guard'a (ya da #pragma
 * once'a) ihtiyaci vardir. M10 Bolum 7. */
struct gadget { int x; };
