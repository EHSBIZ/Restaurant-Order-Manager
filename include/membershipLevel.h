#ifndef MEMBERSHIPLEVEL_H
#define MEMBERSHIPLEVEL_H
#include <bits/stdc++.h>
using namespace std;

class MembershipLevel {
    public:
        virtual double getDiscount() const = 0;
        virtual double getMultiplier() const = 0;
        virtual double getShippingCost() const = 0;
        virtual string getLevelName() const = 0;
        virtual int getRequiredPoints() const = 0;
        virtual string getLevelColor() const = 0;
        virtual ~MembershipLevel();
};

// 0 point
class NormalLevel : public MembershipLevel {
    public: 
        double getDiscount() const override;
        double getMultiplier() const override;
        double getShippingCost() const override;
        string getLevelName() const override;
        int getRequiredPoints() const override;
        string getLevelColor() const override;
};

// 100 point
class SilverLevel : public MembershipLevel {
    public: 
        double getDiscount() const override;
        double getMultiplier() const override;
        double getShippingCost() const override;
        string getLevelName() const override;
        int getRequiredPoints() const override;
        string getLevelColor() const override;
};

// 300 point
class GoldLevel : public MembershipLevel {
    public: 
        double getDiscount() const override;
        double getMultiplier() const override;
        double getShippingCost() const override;
        string getLevelName() const override;
        int getRequiredPoints() const override;
        string getLevelColor() const override;
};

// 700 point
class VIPLevel : public MembershipLevel {
    public: 
        double getDiscount() const override;
        double getMultiplier() const override;
        double getShippingCost() const override;
        string getLevelName() const override;
        int getRequiredPoints() const override;
        string getLevelColor() const override;
};

#endif