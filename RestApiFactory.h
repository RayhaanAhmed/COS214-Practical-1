#ifndef RESTAPIFACTORY_H
#define RESRAPIFACTORY_H

#include "ConnectorFactory.h"

class RestApiFactory : public ConnectorFactory {
    public:
    Connector* createConnector();
};

#endif