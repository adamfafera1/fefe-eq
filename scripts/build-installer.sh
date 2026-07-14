#!/bin/bash
set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
VERSION="1.0.0"
PRODUCT_NAME="FefeEQ"
PKG_ID="com.fefesound.fefeeq"
ARCHIVE_NAME="${PRODUCT_NAME}-${VERSION}-macOS.pkg"

BUILD_DIR="${ROOT_DIR}/build/release"
ARTEFACTS_DIR="${BUILD_DIR}/FefeEQ_artefacts/Release"
AU_SOURCE="${ARTEFACTS_DIR}/AU/FefeEQ.component"
APP_SOURCE="${ARTEFACTS_DIR}/Standalone/FefeEQ.app"

STAGING_DIR="${ROOT_DIR}/staging"
DIST_DIR="${ROOT_DIR}/dist"
PKG_ROOT="${STAGING_DIR}/pkg-root"
PKG_SCRIPTS="${ROOT_DIR}/installer/scripts"
PKG_RESOURCES="${ROOT_DIR}/installer/resources"

export PATH="/opt/homebrew/bin:${PATH}"
export DEVELOPER_DIR="${DEVELOPER_DIR:-/Applications/Xcode.app/Contents/Developer}"

echo "==> Building ${PRODUCT_NAME} (Release)"
cd "${ROOT_DIR}"
cmake --preset release
cmake --build --preset release

if [[ ! -d "${AU_SOURCE}" ]]; then
  echo "Missing AU artefact: ${AU_SOURCE}" >&2
  exit 1
fi

if [[ ! -d "${APP_SOURCE}" ]]; then
  echo "Missing Standalone artefact: ${APP_SOURCE}" >&2
  exit 1
fi

echo "==> Preparing installer staging"
rm -rf "${STAGING_DIR}" "${DIST_DIR}"
mkdir -p "${PKG_ROOT}/Library/Audio/Plug-Ins/Components"
mkdir -p "${PKG_ROOT}/Applications"
mkdir -p "${DIST_DIR}"

cp -R "${AU_SOURCE}" "${PKG_ROOT}/Library/Audio/Plug-Ins/Components/"
cp -R "${APP_SOURCE}" "${PKG_ROOT}/Applications/"

echo "==> Ad-hoc signing built artefacts"
/usr/bin/codesign --force --deep --sign - "${PKG_ROOT}/Library/Audio/Plug-Ins/Components/FefeEQ.component"
/usr/bin/codesign --force --deep --sign - "${PKG_ROOT}/Applications/FefeEQ.app"

echo "==> Building component package"
/usr/bin/pkgbuild \
  --root "${PKG_ROOT}" \
  --install-location "/" \
  --identifier "${PKG_ID}" \
  --version "${VERSION}" \
  --scripts "${PKG_SCRIPTS}" \
  "${DIST_DIR}/FefeEQ-core.pkg"

echo "==> Building installer product"
/usr/bin/productbuild \
  --distribution "${ROOT_DIR}/installer/Distribution.xml" \
  --resources "${PKG_RESOURCES}" \
  --package-path "${DIST_DIR}" \
  "${DIST_DIR}/${ARCHIVE_NAME}"

echo
echo "Installer created:"
echo "  ${DIST_DIR}/${ARCHIVE_NAME}"
echo
echo "Share that .pkg file. Recipients double-click it, enter their password,"
echo "then rescan plugins once in Logic (Plug-in Manager)."
