#ifndef COLOR_H
#define COLOR_H

namespace Color {
    const char* const RED    = "\033[91m";
    const char* const GREEN  = "\033[92m";
    const char* const YELLOW = "\033[93m";
    const char* const BLUE   = "\033[96m";
    const char* const WHITE  = "\033[97m";
    const char* const RESET  =  "\033[0m";

    const char* const BG_BLACK   = "\033[40m";
    const char* const BG_RED     = "\033[41m";
    const char* const BG_GREEN   = "\033[42m";
    const char* const BG_YELLOW  = "\033[43m";
    const char* const BG_BLUE    = "\033[44m";
    const char* const BG_MAGENTA = "\033[45m";
    const char* const BG_CYAN    = "\033[46m";
    const char* const BG_WHITE   = "\033[47m";
    
    const char* const BG_LIGHT_RED    = "\033[101m";
    const char* const BG_LIGHT_GREEN  = "\033[102m";
    const char* const BG_LIGHT_YELLOW = "\033[103m";
    const char* const BG_LIGHT_BLUE   = "\033[104m";
    const char* const BG_LIGHT_MAGENTA = "\033[105m";
    const char* const BG_LIGHT_CYAN   = "\033[106m";
    const char* const BG_LIGHT_WHITE  = "\033[107m";
    
    const char* const BOLD      = "\033[1m";
    const char* const DIM       = "\033[2m";
    const char* const ITALIC    = "\033[3m";
    const char* const UNDERLINE = "\033[4m";
    const char* const BLINK     = "\033[5m";
    const char* const REVERSE   = "\033[7m";
    const char* const HIDDEN    = "\033[8m";
    const char* const STRIKE    = "\033[9m";
}

#endif

/*

    const char* const BLACK   = "\033[30m";
    const char* const RED     = "\033[31m";
    const char* const GREEN   = "\033[32m";
    const char* const YELLOW  = "\033[33m";
    const char* const BLUE    = "\033[34m";
    const char* const MAGENTA = "\033[35m";
    const char* const CYAN    = "\033[36m";
    const char* const WHITE   = "\033[37m";
    const char* const RESET   = "\033[0m";
    
    const char* const LIGHT_RED    = "\033[91m";
    const char* const LIGHT_GREEN  = "\033[92m";
    const char* const LIGHT_YELLOW = "\033[93m";
    const char* const LIGHT_BLUE   = "\033[94m";
    const char* const LIGHT_MAGENTA = "\033[95m";
    const char* const LIGHT_CYAN   = "\033[96m";
    const char* const LIGHT_WHITE  = "\033[97m";
    
    const char* const BG_BLACK   = "\033[40m";
    const char* const BG_RED     = "\033[41m";
    const char* const BG_GREEN   = "\033[42m";
    const char* const BG_YELLOW  = "\033[43m";
    const char* const BG_BLUE    = "\033[44m";
    const char* const BG_MAGENTA = "\033[45m";
    const char* const BG_CYAN    = "\033[46m";
    const char* const BG_WHITE   = "\033[47m";
    
    const char* const BG_LIGHT_RED    = "\033[101m";
    const char* const BG_LIGHT_GREEN  = "\033[102m";
    const char* const BG_LIGHT_YELLOW = "\033[103m";
    const char* const BG_LIGHT_BLUE   = "\033[104m";
    const char* const BG_LIGHT_MAGENTA = "\033[105m";
    const char* const BG_LIGHT_CYAN   = "\033[106m";
    const char* const BG_LIGHT_WHITE  = "\033[107m";
    
    const char* const BOLD      = "\033[1m";
    const char* const DIM       = "\033[2m";
    const char* const ITALIC    = "\033[3m";
    const char* const UNDERLINE = "\033[4m";
    const char* const BLINK     = "\033[5m";
    const char* const REVERSE   = "\033[7m";
    const char* const HIDDEN    = "\033[8m";
    const char* const STRIKE    = "\033[9m";




        cout << Color::BG_CYAN << "This is just a test\n" << Color::RESET;
        cout << Color::BG_LIGHT_RED << "This is just a test\n" << Color::RESET;
        cout << Color::BOLD << "This is just a test\n" << Color::RESET;
        cout << Color::DIM << "This is just a test\n" << Color::RESET;
        cout << Color::ITALIC << "This is just a test\n" << Color::RESET;
        cout << Color::UNDERLINE << "This is just a test\n" << Color::RESET;
        cout << Color::BLINK << "This is just a test\n" << Color::RESET;
        cout << Color::REVERSE << "This is just a test\n" << Color::RESET;
        cout << Color::HIDDEN << "This is just a test\n" << Color::RESET;
        cout << Color::STRIKE << "This is just a test\n" << Color::RESET;

*/
