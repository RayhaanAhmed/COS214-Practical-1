#ifndef CONNECTORFACTORY_H
#define CONNECTORFACTORY_H

class Connector;
class ConnectorFactory {

public:
    virtual Connector* createConnector() = 0;
    virtual ~ConnectorFactory();
};


#endif