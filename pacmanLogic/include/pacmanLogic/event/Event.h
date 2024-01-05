#ifndef OBSERVER_EVENT_H
#define OBSERVER_EVENT_H

#include "EventHandlerBase.h"
#include "EventHandler.h"
#include <map>

template <typename ReturnT,typename ...ParamT>
class Event
{
    typedef std::map<int,std::unique_ptr<EventHandlerBase<ReturnT,ParamT...>>> HandlersMap;
    HandlersMap m_handlers;
    int m_count;

public:
    Event();

    template <typename ListenerT>
    int attach(std::shared_ptr<ListenerT> object, ReturnT (ListenerT::*member)(ParamT...));

    bool detach(int id);

    ReturnT notify(ParamT... param);
};

template<typename ReturnT, typename ...ParamT>
Event<ReturnT, ParamT...>::Event() : m_count(0) {}

template<typename ReturnT, typename ...ParamT>
template <typename ListenerT>
int Event<ReturnT, ParamT...>::attach(std::shared_ptr<ListenerT> object, ReturnT (ListenerT::*member)(ParamT...)) {
    typedef ReturnT (ListenerT::*PtrMember)(ParamT...);
    m_handlers[m_count] = std::make_unique<EventHandler<ListenerT,ReturnT,ParamT...>>(object,member);
    m_count++;
    return m_count-1;
}

template<typename ReturnT, typename ...ParamT>
bool Event<ReturnT, ParamT...>::detach(int id) {
    typename HandlersMap::iterator it = m_handlers.find(id);

    if(it == m_handlers.end())
        return false;

    it->second.reset();
    m_handlers.erase(it);
    return true;
}

template<typename ReturnT, typename ...ParamT>
ReturnT Event<ReturnT, ParamT...>::notify(ParamT... param) {
    typename HandlersMap::iterator it = m_handlers.begin();
    for(; it != m_handlers.end(); it++)
    {
        it->second->notify(param...);
    }

    return true;
}

#endif //OBSERVER_EVENT_H
