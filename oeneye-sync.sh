#!/usr/bin/env bash
set -eo pipefail

REMOTE_BASE="https://raw.githubusercontent.com/kaiolafketelhut/kaiolafketelhut/main"
TARGET_ARTIFACT="fat77.img"
MANIFEST="SHA256SUMS_v2"
SIGNATURE="SHA256SUMS_v2.sig"

echo "Fetching latest artifact manifest and cryptographic signature..."
curl -sSL "$REMOTE_BASE/$MANIFEST" -o REMOTE_MANIFEST
curl -sSL "$REMOTE_BASE/$SIGNATURE" -o REMOTE_SIGNATURE

echo "Verifying GPG detached signature..."
if gpg --verify REMOTE_SIGNATURE REMOTE_MANIFEST; then
    echo "GPG signature verification PASSED!"
else
    echo "ERROR: GPG signature verification FAILED! Manifest is untrusted."
    rm -f REMOTE_MANIFEST REMOTE_SIGNATURE
    exit 1
fi

tr -d '\r' < REMOTE_MANIFEST > MANIFEST_CLEAN

echo "Downloading verified artifact ($TARGET_ARTIFACT)..."
curl -sSL "$REMOTE_BASE/$TARGET_ARTIFACT" -o "$TARGET_ARTIFACT"

echo "Extracting verification entry for $TARGET_ARTIFACT..."
grep "$TARGET_ARTIFACT" MANIFEST_CLEAN > .verify.sum

echo "Verifying SHA-256 checksum..."
if sha256sum --check .verify.sum; then
    echo "Checksum verified successfully for $TARGET_ARTIFACT!"
    rm -f .verify.sum REMOTE_MANIFEST REMOTE_SIGNATURE MANIFEST_CLEAN
else
    echo "ERROR: Checksum mismatch! Verification failed for security."
    rm -f .verify.sum REMOTE_MANIFEST REMOTE_SIGNATURE MANIFEST_CLEAN
    exit 1
fi
