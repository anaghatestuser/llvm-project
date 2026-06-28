"""
Server-side tests for the address-space gdb-remote packets.

A normal (non-accelerator) process exposes no address spaces, so lldb-server's
default handlers reply accordingly: "jAddressSpacesInfo" is unsupported (empty
response) and "qMemRead" returns an error. Processes that expose address spaces
(such as GPUs) override GetAddressSpaces()/ReadMemoryInAddressSpace().
"""

import gdbremote_testcase
from lldbsuite.test.decorators import *
from lldbsuite.test.lldbtest import *


class TestGdbRemoteAddressSpaces(gdbremote_testcase.GdbRemoteTestCaseBase):
    def test_jAddressSpacesInfo_empty_by_default(self):
        self.build()
        self.set_inferior_startup_launch()
        self.prep_debug_monitor_and_inferior()

        # The default GetAddressSpaces() is empty, so the server replies with an
        # empty (unsupported) response.
        self.test_sequence.add_log_lines(
            [
                "read packet: $jAddressSpacesInfo#00",
                "send packet: $#00",
            ],
            True,
        )
        self.expect_gdbremote_sequence()

    def test_qMemRead_errors_by_default(self):
        self.build()
        self.set_inferior_startup_launch()
        self.prep_debug_monitor_and_inferior()

        # The default ReadMemoryInAddressSpace() is unsupported, so the server
        # replies with an error (with or without an error string appended).
        self.test_sequence.add_log_lines(
            [
                "read packet: $qMemRead:addr:1000;space:1;length:4;#00",
                {
                    "direction": "send",
                    "regex": r"^\$E[0-9a-fA-F]+",
                },
            ],
            True,
        )
        self.expect_gdbremote_sequence()
