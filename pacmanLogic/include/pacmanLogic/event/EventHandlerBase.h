#ifndef OBSERVER_EVENTHANDLERBASE_H
#define OBSERVER_EVENTHANDLERBASE_H


template <typename ReturnT,typename ...ParamT>
class EventHandlerBase
{
public:
    virtual ReturnT notify(ParamT... param) = 0;
    virtual ~EventHandlerBase() {};
};


#endif //OBSERVER_EVENTHANDLERBASE_H
