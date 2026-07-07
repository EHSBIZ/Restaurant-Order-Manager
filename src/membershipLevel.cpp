#include "../include/membershipLevel.h"

MembershipLevel::~MembershipLevel() {}

double NormalLevel::getDiscount() const          {return 0.0;}
double NormalLevel::getMultiplier() const        {return 1.0;}
double NormalLevel::getShippingCost() const     {return 10.0;}
string NormalLevel::getLevelName() const    {return "Normal";}
int    NormalLevel::getRequiredPoints() const      {return 0;}
string NormalLevel::getLevelColor() const {return "\033[94m";}

double SilverLevel::getDiscount() const          {return 5.0;}
double SilverLevel::getMultiplier() const        {return 1.2;}
double SilverLevel::getShippingCost() const      {return 8.0;}
string SilverLevel::getLevelName() const    {return "Silver";}
int    SilverLevel::getRequiredPoints() const    {return 100;}
string SilverLevel::getLevelColor() const {return "\033[37m";}

double GoldLevel::getDiscount() const           {return 10.0;}
double GoldLevel::getMultiplier() const          {return 1.5;}
double GoldLevel::getShippingCost() const        {return 5.0;}
string GoldLevel::getLevelName() const        {return "Gold";}
int    GoldLevel::getRequiredPoints() const      {return 300;}
string GoldLevel::getLevelColor() const   {return "\033[33m";}

double VIPLevel::getDiscount() const            {return 15.0;}
double VIPLevel::getMultiplier() const           {return 2.0;}
double VIPLevel::getShippingCost() const         {return 0.0;}
string VIPLevel::getLevelName() const          {return "VIP";}
int    VIPLevel::getRequiredPoints() const       {return 700;}
string VIPLevel::getLevelColor() const    {return "\033[95m";}

