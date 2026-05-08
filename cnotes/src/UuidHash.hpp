#pragma once

#include <QUuid>

struct QUuidHash
{
    std::size_t operator()(const QUuid& id) const
    {
        return qHash(id);
    }
};
