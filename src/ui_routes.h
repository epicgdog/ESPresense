/*
 * Web UI Routes
 *
 * Compressed Size Summary:
 * ui_app_immutable_assets_css: 25,144 bytes
 * ui_html: 4,326 bytes
 * ui_app_immutable_entry_js: 64,995 bytes
 * ui_app_immutable_nodes_js: 590 bytes
 * ui_svg: 456 bytes
 * Total: 95,511 bytes
 */

#pragma once

#include <ESPAsyncWebServer.h>
#include "ui_app_immutable_assets_css.h"
#include "ui_html.h"
#include "ui_app_immutable_entry_js.h"
#include "ui_app_immutable_nodes_js.h"
#include "ui_svg.h"

inline void setupRoutes(AsyncWebServer* server) {
    server->on("/app/immutable/assets/internal.BieM-44V.css", HTTP_GET, serveAppImmutableAssetsInternalBieM_44VCss);
    server->on("/app/immutable/assets/start.BieM-44V.css", HTTP_GET, serveAppImmutableAssetsStartBieM_44VCss);
    server->on("/app/immutable/entry/app.D511Dfvz.js", HTTP_GET, serveAppImmutableEntryAppD511DfvzJs);
    server->on("/app/immutable/entry/start.BPD8lXIx.js", HTTP_GET, serveAppImmutableEntryStartBpd8lXIxJs);
    server->on("/app/immutable/nodes/0.D4g-WRLy.js", HTTP_GET, serveAppImmutableNodes_0D4gWrLyJs);
    server->on("/app/immutable/nodes/1.DNtV-_Px.js", HTTP_GET, serveAppImmutableNodes_1DNtVPxJs);
    server->on("/app/immutable/nodes/2.7xorkqzJ.js", HTTP_GET, serveAppImmutableNodes_2_7xorkqzJJs);
    server->on("/app/immutable/nodes/3.C_rnwnWo.js", HTTP_GET, serveAppImmutableNodes_3CRnwnWoJs);
    server->on("/app/immutable/nodes/4.DAC_j4xV.js", HTTP_GET, serveAppImmutableNodes_4DacJ4xVJs);
    server->on("/app/immutable/nodes/5.Dcts6KyT.js", HTTP_GET, serveAppImmutableNodes_5Dcts6KyTJs);
    server->on("/app/immutable/nodes/6.BtxuF9ju.js", HTTP_GET, serveAppImmutableNodes_6BtxuF9juJs);
    server->on("/app/immutable/nodes/7._EtbGCk9.js", HTTP_GET, serveAppImmutableNodes_7EtbGCk9Js);
    server->on("/favicon.svg", HTTP_GET, serveFaviconSvg);
    // HTML routes
    server->on("/devices", HTTP_GET, serveDevicesHtml);
    server->on("/devices.html", HTTP_GET, serveDevicesHtml);
    server->on("/fingerprints", HTTP_GET, serveFingerprintsHtml);
    server->on("/fingerprints.html", HTTP_GET, serveFingerprintsHtml);
    server->on("/hardware", HTTP_GET, serveHardwareHtml);
    server->on("/hardware.html", HTTP_GET, serveHardwareHtml);
    server->on("/", HTTP_GET, serveIndexHtml);
    server->on("/network", HTTP_GET, serveNetworkHtml);
    server->on("/network.html", HTTP_GET, serveNetworkHtml);
    server->on("/settings", HTTP_GET, serveSettingsHtml);
    server->on("/settings.html", HTTP_GET, serveSettingsHtml);
}
