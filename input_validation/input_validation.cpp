#include "input_validation.h"
#include <iostream>
#include <limits>
#include <cstdlib>
//#include <cstdio>
//#include <cassert>

    // I recommend to use this function with a while loop
    // Also include these:
    /*
        #include <iostream>
        #include <print> can be removed if you remove the console output messages
        #include <limits>
        #include <cstdlib>
        #include <cstdio>
    */
   
namespace InputValidation
{
    void discardLine()
    {
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    bool consumeRemainingLine()
    {
        if(!std::cin)
        {
            if(std::cin.bad()) std::exit(EXIT_FAILURE);
            
            if(std::cin.eof()) std::exit(EXIT_SUCCESS);

            std::cin.clear();

            discardLine();
            
            return false;
        }

        return true;
    }

    bool validateRemainingInput()
    {
        if(std::cin.eof())
        {
            return true;
        }

        if(std::cin.peek() == '\n' || std::cin.eof())
        {
            return true;
        }
        
        discardLine();
        return false;
    }

    void validateExtraction()
    {
        if (!std::cin.eof())
        {
            discardLine();
        }
    }
}