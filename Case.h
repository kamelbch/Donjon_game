#ifndef CASE_H   
#define CASE_H

class Case {  //classe abstraite
public:
    virtual char afficher() = 0; //fonction virtuelle pure cad que toute les classe fille doivent implementé cette focntion 
    virtual ~Case() {}           //destructeur 
};

#endif