#ifndef NETWORK_H
#define NETWORK_H

#include <Arduino.h>
#include <WebSocketsClient.h>

// WebSocket event handler
void webSocketEvent(WStype_t type, uint8_t *payload, size_t length);

// True while the persistent device channel is connected (single-connection
// mode): the core WebSocket is then deliberately down and main.cpp must not
// watchdog/reconnect it. See Network.cpp for the rationale.
extern volatile bool deviceChannelActive;

// Keep-alive for blocking sections: services the core WebSocket, but never
// drives its auto-reconnect while the device channel is active (that would
// resurrect the deliberately released core connection).
void wsKeepAlive();

// Network connectivity checks
bool checkInternetConnectivity();
bool checkServerReachability();

// Non-blocking variants for the main loop. Both checks can block for 10-25 s on
// a flaky link, which froze touch and error screens. The *Poll() calls run the
// check in a short-lived task: the first call starts it and returns false; call
// again on later loop iterations until it returns true with the result in `ok`.
// A result nobody collected within 15 s is discarded and the check restarts.
bool internetCheckPoll(bool &ok);
bool serverCheckPoll(bool &ok);
bool internetCheckReady();   // result waiting to be collected
bool serverCheckReady();
void internetCheckDiscard();  // drop a finished result that is no longer needed
void serverCheckDiscard();

// Diagnostics: reset reason (brownout / watchdog / panic) and a one-line
// snapshot of the link (RSSI, channel, IP, gateway, DNS, heap).
void logBootDiagnostics();
void logNetworkDiagnostics(const char *why);

// WiFi monitoring and recovery
void initWiFiEventHandler();
void applyWiFiCountry();          // regulatory domain DE (channels 1-13), logs the previous one once
void noteWiFiAttemptStarted();    // call right after the first WiFi.begin() in setup()
void checkWiFiStatus();
void checkAndReconnectWiFi();

// ─── NFC Bolt Card (ENABLE_NFC=1 only) ───────────────────────────────────────
// Called by NFCBoltCard.cpp when a valid LNURLW is read from a Bolt Card.
// Sends: {"event":"lnurlw", "lnurlw":"lnurlw://...", "pin":<activePin>}
// The server (zapbox_extension) handles this event:
//   1. Create a Lightning invoice for <pin>
//   2. Call the LNURLW callback with the invoice
//   3. Send the normal "paid" WS event when settled
#ifdef ENABLE_NFC
void nfcLnurlwReceived(const String &lnurlw);
// Called from main.cpp when the user has entered 4 PIN digits.
// HTTP POSTs the PIN to the zapbox_extension so it can complete the LNURLW callback.
void sendPinSubmit(const String &sessionId, const String &pin);
// Persistent device→server WebSocket channel to the zapbox_extension.
// Call from the main loop (Core 1): services the connection, flushes taps
// queued by the NFC task, and gates its own TLS handshake. Bolt Card taps
// prefer this channel and fall back to the HTTPS POST when it is down.
void serviceNfcWebSocket();
// True while a device channel is expected (Bolt Card + zapbox extension) but not
// connected yet and not given up on. Used to delay "ready" at boot.
bool nfcChannelPending();

// Relay trigger counter from the server (public config, zapbox_extension
// v2.7.0+). Raises the replay floor for signed core-WebSocket triggers.
void noteServerTriggerCounter(uint32_t ctr);
#endif

// ─── Authy (LNURL-auth) teach session ────────────────────────────────────────
// Open / close a PIN-protected teach session on the zapbox_extension. The teach
// endpoint answers synchronously (unlike the WS-relayed payment PIN).
bool submitTeachPin(const String &pin);
void stopTeachSession();

#endif // NETWORK_H
