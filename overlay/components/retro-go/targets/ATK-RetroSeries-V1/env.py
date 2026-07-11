# ATK-RetroSeries-V1 target env for Retro-Go (GPL-2.0).
# Standard Retro-Go target env template; selects the esp32s3 IDF target.
import os

os.environ["IDF_TARGET"] = "esp32s3"
os.environ["FW_FORMAT"] = "none"
