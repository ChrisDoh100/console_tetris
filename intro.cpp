#include <iostream>




bool intro(){
    std::cout<<"Welcome to Tetris!........ "<<std::endl;
    std::cout<<"Would you like to have a game? [Y/N]"<<std::endl;
    char userinput{};
    std::cin>>userinput;
    if(userinput=='Y')return true;
    else{
        std::cout<<"Ok maybe some other time!"<<std::endl;
    }
    return false;

}