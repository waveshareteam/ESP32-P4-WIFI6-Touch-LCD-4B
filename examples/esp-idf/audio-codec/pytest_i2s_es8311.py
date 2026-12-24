# SPDX-FileCopyrightText: 2021-2022 Espressif Systems (Shanghai) CO LTD
# SPDX-License-Identifier: CC0-1.0
import pytest
from pytest_embedded import Dut


@pytest.mark.esp32p4
@pytest.mark.generic
@pytest.mark.parametrize("config", ["default", "echo"], indirect=True)
def test_audio_codec(dut: Dut, config: str) -> None:
    if config == "echo":
        dut.expect_exact("24 kHz FL/FR microphone echo started")
    else:
        dut.expect(r"Playing [0-9]+ bytes of 16 kHz stereo PCM")
