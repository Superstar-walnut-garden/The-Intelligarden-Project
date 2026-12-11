Import("env")
import os


def before_build_littlefs(source, target, env):
    print("Building React App...")
    env.Execute("cd intelligarden-web-app && npm run build")
    print("React App built!")
    print("Removing old LittleFS image data...")
    env.Execute("node file_operations.js remove data/dist")
    print("Copying React App to LittleFS...")
    env.Execute("node file_operations.js copy intelligarden-web-app/dist data/dist")


env.AddPreAction("$BUILD_DIR/${ESP32_FS_IMAGE_NAME}.bin", before_build_littlefs)
