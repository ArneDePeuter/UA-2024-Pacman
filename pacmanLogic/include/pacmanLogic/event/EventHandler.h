#ifndef OBSERVER_EVENTHANDLER_H
#define OBSERVER_EVENTHANDLER_H

#include "EventHandlerBase.h"
#include <memory>

template <typename ListenerT,typename ReturnT,typename ...ParamT>
class EventHandler : public EventHandlerBase<ReturnT,ParamT...>
{
    typedef ReturnT (ListenerT::*PtrMember)(ParamT...);
    std::shared_ptr<ListenerT> m_object;
    PtrMember m_member;
public:
    EventHandler(std::shared_ptr<ListenerT> object, PtrMember member);
    ReturnT notify(ParamT... param);
};


template <typename ListenerT,typename ReturnT,typename ...ParamT>
EventHandler<ListenerT,ReturnT,ParamT...>::EventHandler(std::shared_ptr<ListenerT> object, PtrMember member)
: m_object(object), m_member(member) {}

template <typename ListenerT,typename ReturnT,typename ...ParamT>
ReturnT EventHandler<ListenerT, ReturnT, ParamT...>::notify(ParamT... param) {
    return ((*m_object).*m_member)(param...);
}


#endif //OBSERVER_EVENTHANDLER_H
