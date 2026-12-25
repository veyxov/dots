// Holds kanata's `cyr` virtual key while a Tajik input source is active, so
// Cyrillic-only behaviour follows the real input source (fn key, menu, S+D).
import Carbon
import Foundation
import IOKit.hid
import Network

var conn: NWConnection?
var sent: Bool?  // last state kanata got; nil = resend

func cyrillic() -> Bool {
    let src = TISCopyCurrentKeyboardInputSource().takeRetainedValue()
    let id = Unmanaged<CFString>.fromOpaque(TISGetInputSourceProperty(src, kTISPropertyInputSourceID)).takeUnretainedValue() as String
    return id.contains("Tajik")
}

// Send changes only: a repeated message cancels a waiting one-shot Shift. (Kanata
// before 1.13 also stored every repeated Press and could press no key after 64.)
func send() {
    let on = cyrillic()
    if on == sent { return }
    sent = on
    let action = on ? "Press" : "Release"
    let msg = "{\"ActOnFakeKey\":{\"name\":\"cyr\",\"action\":\"\(action)\"}}\n"
    conn?.send(content: msg.data(using: .utf8), completion: .contentProcessed { _ in })
}

// kanata broadcasts layer changes to clients; drain them so its writes never block.
// A reload resets virtual keys, and kanata announces it here.
func drain(_ c: NWConnection) {
    c.receive(minimumIncompleteLength: 1, maximumLength: 65536) { data, _, done, err in
        if let data, String(decoding: data, as: UTF8.self).contains("ConfigFileReload") { sent = nil; send() }
        if done || err != nil { c.cancel(); return }
        drain(c)
    }
}

func connect() {
    let c = NWConnection(host: "127.0.0.1", port: 5829, using: .tcp)
    c.stateUpdateHandler = { state in
        switch state {
        case .ready: sent = nil; send(); drain(c)
        case .failed, .cancelled, .waiting:
            c.cancel()
            DispatchQueue.main.asyncAfter(deadline: .now() + 2) { if conn === c { connect() } }
        default: break
        }
    }
    conn = c
    c.start(queue: .main)
}

// The split board keeps its own language flag; push the real one over its Raw HID
// interface (VID/PID, usage page/usage as in bootloader_rawhid.py) on change and on connect.
var boards: [IOHIDDevice] = []

func sendBoard() {
    var report = [UInt8](repeating: 0, count: 32) // RAW_HID_REPORT_SIZE
    report.replaceSubrange(0..<8, with: Array((cyrillic() ? "SETLANG1" : "SETLANG0").utf8))
    for d in boards { IOHIDDeviceSetReport(d, kIOHIDReportTypeOutput, 0, report, report.count) }
}

let hid = IOHIDManagerCreate(kCFAllocatorDefault, IOOptionBits(kIOHIDOptionsTypeNone))
IOHIDManagerSetDeviceMatching(hid, [kIOHIDVendorIDKey: 0xE126, kIOHIDProductIDKey: 0x0080,
    kIOHIDPrimaryUsagePageKey: 0xFF60, kIOHIDPrimaryUsageKey: 0x61] as CFDictionary)
IOHIDManagerRegisterDeviceMatchingCallback(hid, { _, _, _, d in boards.append(d); sendBoard() }, nil)
IOHIDManagerRegisterDeviceRemovalCallback(hid, { _, _, _, d in boards.removeAll { $0 == d } }, nil)
IOHIDManagerScheduleWithRunLoop(hid, CFRunLoopGetMain(), CFRunLoopMode.defaultMode.rawValue)
IOHIDManagerOpen(hid, IOOptionBits(kIOHIDOptionsTypeNone))

DistributedNotificationCenter.default().addObserver(
    forName: NSNotification.Name(kTISNotifySelectedKeyboardInputSourceChanged as String),
    object: nil, queue: .main) { _ in send(); sendBoard() }
// Catches a missed notification; send() skips unchanged states.
Timer.scheduledTimer(withTimeInterval: 10, repeats: true) { _ in send() }
connect()
RunLoop.main.run()
