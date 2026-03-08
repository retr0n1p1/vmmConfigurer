#include "configurationJson.h"

QJsonObject vmmChannelConfigToJson(vmmConfig config, int channel) {
  QJsonObject json; // maybe QJsonArray ?
  json["sc"] = config.getValue(vmmTypes::ChannelRegFields::sc, channel);
  json["sl"] = config.getValue(vmmTypes::ChannelRegFields::sl, channel);
  json["st"] = config.getValue(vmmTypes::ChannelRegFields::st, channel);
  json["sth"] = config.getValue(vmmTypes::ChannelRegFields::sth, channel);
  json["sm"] = config.getValue(vmmTypes::ChannelRegFields::sm, channel);
  json["smx"] = config.getValue(vmmTypes::ChannelRegFields::smx, channel);
  json["sd"] = config.getValue(vmmTypes::ChannelRegFields::sd, channel);
  json["sz10b"] = config.getValue(vmmTypes::ChannelRegFields::sz10b, channel);
  json["sz8b"] = config.getValue(vmmTypes::ChannelRegFields::sz8b, channel);
  json["sz6b"] = config.getValue(vmmTypes::ChannelRegFields::sz6b, channel);
  return json;
}

QJsonObject vmmConfigToJson(vmmConfig config) {
  QJsonObject json;

  // Global Reg, first bank
  json["sp"] = config.getValue(vmmTypes::GlobalRegFirstBankFields::sp);
  json["sdp"] = config.getValue(vmmTypes::GlobalRegFirstBankFields::sdp);
  json["sbmx"] = config.getValue(vmmTypes::GlobalRegFirstBankFields::sbmx);
  json["sbft"] = config.getValue(vmmTypes::GlobalRegFirstBankFields::sbft);
  json["sbfp"] = config.getValue(vmmTypes::GlobalRegFirstBankFields::sbfp);
  json["sbfm"] = config.getValue(vmmTypes::GlobalRegFirstBankFields::sbfm);
  json["slg"] = config.getValue(vmmTypes::GlobalRegFirstBankFields::slg);
  json["sm"] = config.getValue(vmmTypes::GlobalRegFirstBankFields::sm);
  json["scmx"] = config.getValue(vmmTypes::GlobalRegFirstBankFields::scmx);
  json["sfa"] = config.getValue(vmmTypes::GlobalRegFirstBankFields::sfa);
  json["sfam"] = config.getValue(vmmTypes::GlobalRegFirstBankFields::sfam);
  json["st"] = config.getValue(vmmTypes::GlobalRegFirstBankFields::st);
  json["sfm"] = config.getValue(vmmTypes::GlobalRegFirstBankFields::sfm);
  json["sg"] = config.getValue(vmmTypes::GlobalRegFirstBankFields::sg);
  json["sng"] = config.getValue(vmmTypes::GlobalRegFirstBankFields::sng);
  json["stot"] = config.getValue(vmmTypes::GlobalRegFirstBankFields::stot);
  json["sttt"] = config.getValue(vmmTypes::GlobalRegFirstBankFields::sttt);
  json["ssh"] = config.getValue(vmmTypes::GlobalRegFirstBankFields::ssh);
  json["stc"] = config.getValue(vmmTypes::GlobalRegFirstBankFields::stc);
  json["sdt"] = config.getValue(vmmTypes::GlobalRegFirstBankFields::sdt);
  json["sdp10"] = config.getValue(vmmTypes::GlobalRegFirstBankFields::sdp10);
  json["sc10b"] = config.getValue(vmmTypes::GlobalRegFirstBankFields::sc10b);
  json["sc8b"] = config.getValue(vmmTypes::GlobalRegFirstBankFields::sc8b);
  json["sc6b"] = config.getValue(vmmTypes::GlobalRegFirstBankFields::sc6b);
  json["s8b"] = config.getValue(vmmTypes::GlobalRegFirstBankFields::s8b);
  json["s6b"] = config.getValue(vmmTypes::GlobalRegFirstBankFields::s6b);
  json["s10b"] = config.getValue(vmmTypes::GlobalRegFirstBankFields::s10b);
  json["sdcks"] = config.getValue(vmmTypes::GlobalRegFirstBankFields::sdcks);
  json["sdcka"] = config.getValue(vmmTypes::GlobalRegFirstBankFields::sdcka);
  json["sdck6b"] = config.getValue(vmmTypes::GlobalRegFirstBankFields::sdck6b);
  json["sdrv"] = config.getValue(vmmTypes::GlobalRegFirstBankFields::sdrv);
  json["stpp"] = config.getValue(vmmTypes::GlobalRegFirstBankFields::stpp);
  json["slvs"] = config.getValue(vmmTypes::GlobalRegFirstBankFields::slvs);
  json["s32"] = config.getValue(vmmTypes::GlobalRegFirstBankFields::s32);
  json["stcr"] = config.getValue(vmmTypes::GlobalRegFirstBankFields::stcr);
  json["ssart"] = config.getValue(vmmTypes::GlobalRegFirstBankFields::ssart);
  json["srec"] = config.getValue(vmmTypes::GlobalRegFirstBankFields::srec);
  json["stlc"] = config.getValue(vmmTypes::GlobalRegFirstBankFields::stlc);
  json["sbip"] = config.getValue(vmmTypes::GlobalRegFirstBankFields::sbip);
  json["srat"] = config.getValue(vmmTypes::GlobalRegFirstBankFields::srat);
  json["sfrst"] = config.getValue(vmmTypes::GlobalRegFirstBankFields::sfrst);
  json["slvsbc"] = config.getValue(vmmTypes::GlobalRegFirstBankFields::slvsbc);
  json["slvstp"] = config.getValue(vmmTypes::GlobalRegFirstBankFields::slvstp);
  json["slvstk"] = config.getValue(vmmTypes::GlobalRegFirstBankFields::slvstk);
  json["slvsdt"] = config.getValue(vmmTypes::GlobalRegFirstBankFields::slvsdt);
  json["slvsart"] = config.getValue(vmmTypes::GlobalRegFirstBankFields::slvsart);
  json["slvstki"] = config.getValue(vmmTypes::GlobalRegFirstBankFields::slvstki);
  json["slvsena"] = config.getValue(vmmTypes::GlobalRegFirstBankFields::slvsena);
  json["slvs6b"] = config.getValue(vmmTypes::GlobalRegFirstBankFields::slvs6b);
  json["sL0enaV"] = config.getValue(vmmTypes::GlobalRegFirstBankFields::sL0enaV);
  json["slh"] = config.getValue(vmmTypes::GlobalRegFirstBankFields::slh);
  json["slxh"] = config.getValue(vmmTypes::GlobalRegFirstBankFields::slxh);
  json["stgc"] = config.getValue(vmmTypes::GlobalRegFirstBankFields::stgc);

  // Channel Regs,
  for (auto channel = 0; channel < vmmConfig::getNChannels(); channel++) {
    QString fieldName = QStringLiteral("channel_%1").arg(channel);
    json[fieldName] = vmmChannelConfigToJson(config, channel);
  }

  // Global regs, second banks
  json["nskipm_i"] = config.getValue(vmmTypes::GlobalRegSecondBankFields::nskipm_i);
  json["sL0cktest"] = config.getValue(vmmTypes::GlobalRegSecondBankFields::sL0cktest);
  json["sL0dckinv"] = config.getValue(vmmTypes::GlobalRegSecondBankFields::sL0dckinv);
  json["sL0ckinv"] = config.getValue(vmmTypes::GlobalRegSecondBankFields::sL0ckinv);
  json["sL0ena"] = config.getValue(vmmTypes::GlobalRegSecondBankFields::sL0ena);
  json["truncate_i"] = config.getValue(vmmTypes::GlobalRegSecondBankFields::truncate_i);
  json["nskip_i"] = config.getValue(vmmTypes::GlobalRegSecondBankFields::nskip_i);
  json["window_i"] = config.getValue(vmmTypes::GlobalRegSecondBankFields::window_i);
  json["rollover_i"] = config.getValue(vmmTypes::GlobalRegSecondBankFields::rollover_i);
  json["l0offset_i"] = config.getValue(vmmTypes::GlobalRegSecondBankFields::l0offset_i);
  json["offset_i"] = config.getValue(vmmTypes::GlobalRegSecondBankFields::offset_i);

  return json;
}

void vmmChannelConfigFromJson(vmmConfig &config, QJsonObject json, int channel) {
  if (const QJsonValue v = json["sc"]; v.isDouble()) // maybe isBool
    config.setValue(vmmTypes::ChannelRegFields::sc, channel, v.toInteger()); // maybe toBool
  if (const QJsonValue v = json["sl"]; v.isDouble()) // maybe isBool
    config.setValue(vmmTypes::ChannelRegFields::sl, channel, v.toInteger()); // maybe toBool
  if (const QJsonValue v = json["st"]; v.isDouble()) // maybe isBool
    config.setValue(vmmTypes::ChannelRegFields::st, channel, v.toInteger()); // maybe toBool
  if (const QJsonValue v = json["sth"]; v.isDouble()) // maybe isBool
    config.setValue(vmmTypes::ChannelRegFields::sth, channel, v.toInteger()); // maybe toBool
  if (const QJsonValue v = json["sm"]; v.isDouble()) // maybe isBool
    config.setValue(vmmTypes::ChannelRegFields::sm, channel, v.toInteger()); // maybe toBool
  if (const QJsonValue v = json["smx"]; v.isDouble()) // maybe isBool
    config.setValue(vmmTypes::ChannelRegFields::smx, channel, v.toInteger()); // maybe toBool
  if (const QJsonValue v = json["sd"]; v.isDouble())
    config.setValue(vmmTypes::ChannelRegFields::sd, channel, v.toInteger());
  if (const QJsonValue v = json["sz10b"]; v.isDouble())
    config.setValue(vmmTypes::ChannelRegFields::sz10b, channel, v.toInteger());
  if (const QJsonValue v = json["sz8b"]; v.isDouble())
    config.setValue(vmmTypes::ChannelRegFields::sz8b, channel, v.toInteger());
  if (const QJsonValue v = json["sz6b"]; v.isDouble())
    config.setValue(vmmTypes::ChannelRegFields::sz6b, channel, v.toInteger());
}

vmmConfig vmmConfigFromJson(QJsonObject json) {
  vmmConfig config;

  // Global Reg, first bank
  if (const QJsonValue v = json["sp"]; v.isDouble()) // maybe isBool
    config.setValue(vmmTypes::GlobalRegFirstBankFields::sp, v.toInteger()); // maybe toBool
  if (const QJsonValue v = json["sdp"]; v.isDouble()) // maybe isBool
    config.setValue(vmmTypes::GlobalRegFirstBankFields::sdp, v.toInteger()); // maybe toBool
  if (const QJsonValue v = json["sbmx"]; v.isDouble()) // maybe isBool
    config.setValue(vmmTypes::GlobalRegFirstBankFields::sbmx, v.toInteger()); // maybe toBool
  if (const QJsonValue v = json["sbft"]; v.isDouble()) // maybe isBool
    config.setValue(vmmTypes::GlobalRegFirstBankFields::sbft, v.toInteger()); // maybe toBool
  if (const QJsonValue v = json["sbfp"]; v.isDouble()) // maybe isBool
    config.setValue(vmmTypes::GlobalRegFirstBankFields::sbfp, v.toInteger()); // maybe toBool
  if (const QJsonValue v = json["sbfm"]; v.isDouble()) // maybe isBool
    config.setValue(vmmTypes::GlobalRegFirstBankFields::sbfm, v.toInteger()); // maybe toBool
  if (const QJsonValue v = json["slg"]; v.isDouble()) // maybe isBool
    config.setValue(vmmTypes::GlobalRegFirstBankFields::slg, v.toInteger()); // maybe toBool
  if (const QJsonValue v = json["sm"]; v.isDouble())
    config.setValue(vmmTypes::GlobalRegFirstBankFields::sm, v.toInteger());
  if (const QJsonValue v = json["scmx"]; v.isDouble()) // maybe isBool
    config.setValue(vmmTypes::GlobalRegFirstBankFields::scmx, v.toInteger()); // maybe toBool
  if (const QJsonValue v = json["sfa"]; v.isDouble()) // maybe isBool
    config.setValue(vmmTypes::GlobalRegFirstBankFields::sfa, v.toInteger()); // maybe toBool
  if (const QJsonValue v = json["sfam"]; v.isDouble()) // maybe isBool
    config.setValue(vmmTypes::GlobalRegFirstBankFields::sfam, v.toInteger()); // maybe toBool
  if (const QJsonValue v = json["st"]; v.isDouble())
    config.setValue(vmmTypes::GlobalRegFirstBankFields::st, v.toInteger());
  if (const QJsonValue v = json["sfm"]; v.isDouble()) // maybe isBool
    config.setValue(vmmTypes::GlobalRegFirstBankFields::sfm, v.toInteger()); // maybe toBool
  if (const QJsonValue v = json["sg"]; v.isDouble())
    config.setValue(vmmTypes::GlobalRegFirstBankFields::sg, v.toInteger());
  if (const QJsonValue v = json["sng"]; v.isDouble()) // maybe isBool
    config.setValue(vmmTypes::GlobalRegFirstBankFields::sng, v.toInteger()); // maybe toBool
  if (const QJsonValue v = json["stot"]; v.isDouble()) // maybe isBool
    config.setValue(vmmTypes::GlobalRegFirstBankFields::stot, v.toInteger()); // maybe toBool
  if (const QJsonValue v = json["sttt"]; v.isDouble()) // maybe isBool
    config.setValue(vmmTypes::GlobalRegFirstBankFields::sttt, v.toInteger()); // maybe toBool
  if (const QJsonValue v = json["ssh"]; v.isDouble()) // maybe isBool
    config.setValue(vmmTypes::GlobalRegFirstBankFields::ssh, v.toInteger()); // maybe toBool
  if (const QJsonValue v = json["stc"]; v.isDouble())
    config.setValue(vmmTypes::GlobalRegFirstBankFields::stc, v.toInteger());
  if (const QJsonValue v = json["sdt"]; v.isDouble())
    config.setValue(vmmTypes::GlobalRegFirstBankFields::sdt, v.toInteger());
  if (const QJsonValue v = json["sdp10"]; v.isDouble())
    config.setValue(vmmTypes::GlobalRegFirstBankFields::sdp10, v.toInteger());
  if (const QJsonValue v = json["sc10b"]; v.isDouble())
    config.setValue(vmmTypes::GlobalRegFirstBankFields::sc10b, v.toInteger());
  if (const QJsonValue v = json["sc8b"]; v.isDouble())
    config.setValue(vmmTypes::GlobalRegFirstBankFields::sc8b, v.toInteger());
  if (const QJsonValue v = json["sc6b"]; v.isDouble())
    config.setValue(vmmTypes::GlobalRegFirstBankFields::sc6b, v.toInteger());
  if (const QJsonValue v = json["s8b"]; v.isDouble()) // maybe isBool
    config.setValue(vmmTypes::GlobalRegFirstBankFields::s8b, v.toInteger()); // maybe toBool
  if (const QJsonValue v = json["s6b"]; v.isDouble()) // maybe isBool
    config.setValue(vmmTypes::GlobalRegFirstBankFields::s6b, v.toInteger()); // maybe toBool
  if (const QJsonValue v = json["s10b"]; v.isDouble()) // maybe isBool
    config.setValue(vmmTypes::GlobalRegFirstBankFields::s10b, v.toInteger()); // maybe toBool
  if (const QJsonValue v = json["sdcks"]; v.isDouble()) // maybe isBool
    config.setValue(vmmTypes::GlobalRegFirstBankFields::sdcks, v.toInteger()); // maybe toBool
  if (const QJsonValue v = json["sdcka"]; v.isDouble()) // maybe isBool
    config.setValue(vmmTypes::GlobalRegFirstBankFields::sdcka, v.toInteger()); // maybe toBool
  if (const QJsonValue v = json["sdck6b"]; v.isDouble()) // maybe isBool
    config.setValue(vmmTypes::GlobalRegFirstBankFields::sdck6b, v.toInteger()); // maybe toBool
  if (const QJsonValue v = json["sdrv"]; v.isDouble()) // maybe isBool
    config.setValue(vmmTypes::GlobalRegFirstBankFields::sdrv, v.toInteger()); // maybe toBool
  if (const QJsonValue v = json["stpp"]; v.isDouble()) // maybe isBool
    config.setValue(vmmTypes::GlobalRegFirstBankFields::stpp, v.toInteger()); // maybe toBool
  if (const QJsonValue v = json["slvs"]; v.isDouble()) // maybe isBool
    config.setValue(vmmTypes::GlobalRegFirstBankFields::slvs, v.toInteger()); // maybe toBool
  if (const QJsonValue v = json["s32"]; v.isDouble()) // maybe isBool
    config.setValue(vmmTypes::GlobalRegFirstBankFields::s32, v.toInteger()); // maybe toBool
  if (const QJsonValue v = json["stcr"]; v.isDouble()) // maybe isBool
    config.setValue(vmmTypes::GlobalRegFirstBankFields::stcr, v.toInteger()); // maybe toBool
  if (const QJsonValue v = json["ssart"]; v.isDouble()) // maybe isBool
    config.setValue(vmmTypes::GlobalRegFirstBankFields::ssart, v.toInteger()); // maybe toBool
  if (const QJsonValue v = json["srec"]; v.isDouble()) // maybe isBool
    config.setValue(vmmTypes::GlobalRegFirstBankFields::srec, v.toInteger()); // maybe toBool
  if (const QJsonValue v = json["stlc"]; v.isDouble()) // maybe isBool
    config.setValue(vmmTypes::GlobalRegFirstBankFields::stlc, v.toInteger()); // maybe toBool
  if (const QJsonValue v = json["sbip"]; v.isDouble()) // maybe isBool
    config.setValue(vmmTypes::GlobalRegFirstBankFields::sbip, v.toInteger()); // maybe toBool
  if (const QJsonValue v = json["srat"]; v.isDouble()) // maybe isBool
    config.setValue(vmmTypes::GlobalRegFirstBankFields::srat, v.toInteger()); // maybe toBool
  if (const QJsonValue v = json["sfrst"]; v.isDouble()) // maybe isBool
    config.setValue(vmmTypes::GlobalRegFirstBankFields::sfrst, v.toInteger()); // maybe toBool
  if (const QJsonValue v = json["slvsbc"]; v.isDouble()) // maybe isBool
    config.setValue(vmmTypes::GlobalRegFirstBankFields::slvsbc, v.toInteger()); // maybe toBool
  if (const QJsonValue v = json["slvstp"]; v.isDouble()) // maybe isBool
    config.setValue(vmmTypes::GlobalRegFirstBankFields::slvstp, v.toInteger()); // maybe toBool
  if (const QJsonValue v = json["slvstk"]; v.isDouble()) // maybe isBool
    config.setValue(vmmTypes::GlobalRegFirstBankFields::slvstk, v.toInteger()); // maybe toBool
  if (const QJsonValue v = json["slvsdt"]; v.isDouble()) // maybe isBool
    config.setValue(vmmTypes::GlobalRegFirstBankFields::slvsdt, v.toInteger()); // maybe toBool
  if (const QJsonValue v = json["slvsart"]; v.isDouble()) // maybe isBool
    config.setValue(vmmTypes::GlobalRegFirstBankFields::slvsart, v.toInteger()); // maybe toBool
  if (const QJsonValue v = json["slvstki"]; v.isDouble()) // maybe isBool
    config.setValue(vmmTypes::GlobalRegFirstBankFields::slvstki, v.toInteger()); // maybe toBool
  if (const QJsonValue v = json["slvsena"]; v.isDouble()) // maybe isBool
    config.setValue(vmmTypes::GlobalRegFirstBankFields::slvsena, v.toInteger()); // maybe toBool
  if (const QJsonValue v = json["slvs6b"]; v.isDouble()) // maybe isBool
    config.setValue(vmmTypes::GlobalRegFirstBankFields::slvs6b, v.toInteger()); // maybe toBool
  if (const QJsonValue v = json["sL0enaV"]; v.isDouble()) // maybe isBool
    config.setValue(vmmTypes::GlobalRegFirstBankFields::sL0enaV, v.toInteger()); // maybe toBool
  if (const QJsonValue v = json["slh"]; v.isDouble()) // maybe isBool
    config.setValue(vmmTypes::GlobalRegFirstBankFields::slh, v.toInteger()); // maybe toBool
  if (const QJsonValue v = json["slxh"]; v.isDouble()) // maybe isBool
    config.setValue(vmmTypes::GlobalRegFirstBankFields::slxh, v.toInteger()); // maybe toBool
  if (const QJsonValue v = json["stgc"]; v.isDouble()) // maybe isBool
    config.setValue(vmmTypes::GlobalRegFirstBankFields::stgc, v.toInteger()); // maybe toBool

  // Channel Regs,
  for (auto channel = 0; channel < vmmConfig::getNChannels(); channel++) {
    QString fieldName = QStringLiteral("channel_%1").arg(channel);
    if (const QJsonValue v = json[fieldName]; v.isObject()){
      auto vo = v.toObject();
      vmmChannelConfigFromJson(config, v.toObject(), channel);
    }
  }

  // Global regs, second banks
  if (const QJsonValue v = json["nskipm_i"]; v.isDouble()) // maybe isBool
    config.setValue(vmmTypes::GlobalRegSecondBankFields::nskipm_i, v.toInteger()); // maybe toBool
  if (const QJsonValue v = json["sL0cktest"]; v.isDouble()) // maybe isBool
    config.setValue(vmmTypes::GlobalRegSecondBankFields::sL0cktest, v.toInteger()); // maybe toBool
  if (const QJsonValue v = json["sL0dckinv"]; v.isDouble()) // maybe isBool
    config.setValue(vmmTypes::GlobalRegSecondBankFields::sL0dckinv, v.toInteger()); // maybe toBool
  if (const QJsonValue v = json["sL0ckinv"]; v.isDouble()) // maybe isBool
    config.setValue(vmmTypes::GlobalRegSecondBankFields::sL0ckinv, v.toInteger()); // maybe toBool
  if (const QJsonValue v = json["sL0ena"]; v.isDouble()) // maybe isBool
    config.setValue(vmmTypes::GlobalRegSecondBankFields::sL0ena, v.toInteger()); // maybe toBool
  if (const QJsonValue v = json["truncate_i"]; v.isDouble())
    config.setValue(vmmTypes::GlobalRegSecondBankFields::truncate_i, v.toInteger());
  if (const QJsonValue v = json["nskip_i"]; v.isDouble())
    config.setValue(vmmTypes::GlobalRegSecondBankFields::nskip_i, v.toInteger());
  if (const QJsonValue v = json["window_i"]; v.isDouble())
    config.setValue(vmmTypes::GlobalRegSecondBankFields::window_i, v.toInteger());
  if (const QJsonValue v = json["rollover_i"]; v.isDouble())
    config.setValue(vmmTypes::GlobalRegSecondBankFields::rollover_i, v.toInteger());
  if (const QJsonValue v = json["l0offset_i"]; v.isDouble())
    config.setValue(vmmTypes::GlobalRegSecondBankFields::l0offset_i, v.toInteger());
  if (const QJsonValue v = json["offset_i"]; v.isDouble())
    config.setValue(vmmTypes::GlobalRegSecondBankFields::offset_i, v.toInteger());

  return config;
}