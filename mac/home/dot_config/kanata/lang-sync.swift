// Holds kanata's `cyr` virtual key while a Tajik input source is active, so
// Cyrillic-only behaviour follows the real input source (fn key, menu, S+D).
import Carbon
import Foundation
import Network

var conn: NWConnection?

func cyrillic() -> Bool {
    let src = TISCopyCurrentKeyboardInputSource().takeRetainedValue()
    let id = Unmanaged<CFString>.fromOpaque(TISGetInputSourceProperty(src, kTISPropertyInputSourceID)).takeUnretainedValue() as String
    return id.contains("Tajik")
}

func send() {
    let action = cyrillic() ? "Press" : "Release"
    let msg = "{\"ActOnFakeKey\":{\"name\":\"cyr\",\"action\":\"\(action)\"}}\n"
    conn?.send(content: msg.data(using: .utf8), completion: .contentProcessed { _ in })
}

// kanata broadcasts layer changes to clients; drain them so its writes never block.
func drain(_ c: NWConnection) {
    c.receive(minimumIncompleteLength: 1, maximumLength: 65536) { _, _, done, err in
        if done || err != nil { c.cancel(); return }
        drain(c)
    }
}

func connect() {
    let c = NWConnection(host: "127.0.0.1", port: 5829, using: .tcp)
    c.stateUpdateHandler = { state in
        switch state {
        case .ready: send(); drain(c)
        case .failed, .cancelled, .waiting:
            c.cancel()
            DispatchQueue.main.asyncAfter(deadline: .now() + 2) { if conn === c { connect() } }
        default: break
        }
    }
    conn = c
    c.start(queue: .main)
}

DistributedNotificationCenter.default().addObserver(
    forName: NSNotification.Name(kTISNotifySelectedKeyboardInputSourceChanged as String),
    object: nil, queue: .main) { _ in send() }
// A kanata reload resets virtual keys; resend periodically.
Timer.scheduledTimer(withTimeInterval: 10, repeats: true) { _ in send() }
connect()
RunLoop.main.run()
