#pragma once

#include <cstdint>
#include <string>
using std::string;

#include "stmCommunication.h"
#include "vmmConfig.h"
#include "vmmTypes.h"

#include <QJsonObject>
#include <QJsonArray>
#include <QString>

QJsonObject vmmChannelConfigToJson(vmmConfig config, int channel);
QJsonObject vmmConfigToJson(vmmConfig config);
vmmConfig vmmConfigFromJson(QJsonObject json);
void vmmChannelConfigFromJson(vmmConfig &config, QJsonObject json, int channel);