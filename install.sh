#!/usr/bin/env bash
#
# One-line installer for Lucky TetherConnect Suite (macOS)
# Built by Krishnova Technologies
#
# Usage:
#   curl -fsSL https://raw.githubusercontent.com/LuckyTankBassi/LuckyTetherConnectSuit/main/install.sh | bash
#
set -euo pipefail

REPO="LuckyTankBassi/LuckyTetherConnectSuit"
APP_NAME="LuckyTetherConnectSuite.app"
DEST="/Applications/${APP_NAME}"
FALLBACK_URL="https://github.com/${REPO}/releases/download/v1.0.0/LuckyTetherConnectSuite-1.0.0.dmg"

log() { printf '\033[32m==>\033[0m %s\n' "$1"; }
die() { printf '\033[31merror:\033[0m %s\n' "$1" >&2; exit 1; }

[[ "$(uname -s)" == "Darwin" ]] || die "Lucky TetherConnect Suite only supports macOS."

TMP_DIR="$(mktemp -d)"
MOUNT_DIR="${TMP_DIR}/mnt"
DMG_PATH="${TMP_DIR}/LuckyTetherConnectSuite.dmg"

cleanup() {
  if mount | grep -q "${MOUNT_DIR}"; then
    hdiutil detach "${MOUNT_DIR}" -quiet || true
  fi
  rm -rf "${TMP_DIR}"
}
trap cleanup EXIT

log "Finding latest Lucky TetherConnect Suite release..."
DMG_URL="$(curl -fsSL "https://api.github.com/repos/${REPO}/releases/latest" 2>/dev/null \
  | sed -n 's/.*"browser_download_url": *"\([^"]*\.dmg\)".*/\1/p' | head -1 || true)"

if [[ -z "${DMG_URL}" ]]; then
  DMG_URL="${FALLBACK_URL}"
fi

log "Downloading ${DMG_URL}..."
curl -fsSL --retry 3 -o "${DMG_PATH}" "${DMG_URL}"

log "Mounting disk image..."
mkdir -p "${MOUNT_DIR}"
hdiutil attach "${DMG_PATH}" -nobrowse -quiet -mountpoint "${MOUNT_DIR}"

[[ -d "${MOUNT_DIR}/${APP_NAME}" ]] || die "${APP_NAME} not found inside disk image."

log "Installing to ${DEST}..."
if [[ -w "/Applications" ]]; then
  rm -rf "${DEST}"
  ditto "${MOUNT_DIR}/${APP_NAME}" "${DEST}"
  xattr -dr com.apple.quarantine "${DEST}" 2>/dev/null || true
else
  sudo rm -rf "${DEST}"
  sudo ditto "${MOUNT_DIR}/${APP_NAME}" "${DEST}"
  sudo xattr -dr com.apple.quarantine "${DEST}" 2>/dev/null || true
fi

log "Done! Launching Lucky TetherConnect Suite..."
open "${DEST}"
