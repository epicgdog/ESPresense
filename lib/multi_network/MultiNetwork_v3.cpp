#ifdef ARDUINO_V3

#include "MultiNetwork.h"

#include <HeadlessWiFiSettings.h>
#include <Network.h>

#if defined(CONFIG_USE_SPI_ETHERNET)
#include <ETH.h>
#include <SPI.h>
#endif

#include "../../include/Logger.h"

namespace {

NetworkInterface *defaultInterface() {
  return Network.getDefaultInterface();
}

#if defined(CONFIG_USE_SPI_ETHERNET)
bool hasAddress(const IPAddress &ip) {
  return ip[0] != 0;
}

constexpr int kNoEthernet = 0;
constexpr int kWaveshareS3ETH = 14;

static SPIClass eth_spi(FSPI);
#endif

}  // namespace

bool MultiNetworkManager::supportsEthernet() const {
#if defined(CONFIG_USE_SPI_ETHERNET)
  return true;
#else
  return false;
#endif
}

IPAddress MultiNetworkManager::localIP() const {
#if defined(CONFIG_USE_SPI_ETHERNET)
  const auto ethIp = ETH.localIP();
  if (hasAddress(ethIp)) return ethIp;
#endif
  auto *iface = defaultInterface();
  return iface ? iface->localIP() : IPAddress();
}

IPAddress MultiNetworkManager::dnsIP() const {
#if defined(CONFIG_USE_SPI_ETHERNET)
  const auto ethDns = ETH.dnsIP();
  if (hasAddress(ethDns)) return ethDns;
#endif
  auto *iface = defaultInterface();
  return iface ? iface->dnsIP() : IPAddress();
}

const char *MultiNetworkManager::getHostname() const {
#if defined(CONFIG_USE_SPI_ETHERNET)
  if (hasAddress(ETH.localIP())) return ETH.getHostname();
#endif
  return Network.getHostname();
}

bool MultiNetworkManager::isOnline() const {
#if defined(CONFIG_USE_SPI_ETHERNET)
  if (hasAddress(ETH.localIP())) return true;
#endif
  auto *iface = defaultInterface();
  return iface && iface->connected() && iface->hasIP();
}

bool MultiNetworkManager::initEthernet(int ethernetType) {
#if defined(CONFIG_USE_SPI_ETHERNET)
  static bool ethernetInitialized = false;
  if (ethernetInitialized) return true;
  if (ethernetType != kWaveshareS3ETH) return false;

  eth_spi.begin(ETH_SPI_SCK, ETH_SPI_MISO, ETH_SPI_MOSI, -1);
  if (!ETH.begin(ETH_PHY_W5500, 1, ETH_SPI_CS, ETH_SPI_INT, ETH_SPI_RST, eth_spi)) {
    return false;
  }

  ethernetInitialized = true;
  return true;
#else
  (void)ethernetType;
  return false;
#endif
}

bool MultiNetworkManager::connect(int ethernetType, int ethernet_wait_seconds, int wifi_wait_seconds, const char *hostname) {
#if defined(CONFIG_USE_SPI_ETHERNET)
  if (ethernetType > kNoEthernet) {
    Log.print(F("Connecting to Ethernet"));

    const unsigned long start = millis();
    if (!initEthernet(ethernetType)) {
      Log.println(F(" init failed."));
    } else {
      ETH.config(INADDR_NONE, INADDR_NONE, INADDR_NONE, INADDR_NONE);
      ETH.setHostname(hostname);
      while (!hasAddress(ETH.localIP()) && (ethernet_wait_seconds < 0 || (millis() - start) < static_cast<unsigned long>(ethernet_wait_seconds) * 1000UL)) {
        Log.print(".");
        delay(100);
      }

      if (hasAddress(ETH.localIP())) {
        Log.println(F(" success!"));
        return true;
      }

      Log.println(F(" failed."));
    }
  }
#else
  (void)ethernetType;
  (void)ethernet_wait_seconds;
#endif

  if (hostname && hostname[0] != '\0') {
    Network.setHostname(hostname);
  }
  return HeadlessWiFiSettings.connect(true, wifi_wait_seconds);
}

MultiNetworkManager MultiNetwork;

#endif
