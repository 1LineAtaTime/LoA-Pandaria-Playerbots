#pragma once

#include "QueryHolder.h"

class LoginQueryHolder : public CharacterDatabaseQueryHolder
{
private:
    uint32 m_accountId;
    ObjectGuid m_guid;
    bool m_isBot;
public:
    LoginQueryHolder(uint32 accountId, ObjectGuid guid, bool isBot = false)
        : m_accountId(accountId), m_guid(guid), m_isBot(isBot) { }
    ObjectGuid GetGuid() const { return m_guid; }
    uint32 GetAccountId() const { return m_accountId; }
    bool Initialize();
};