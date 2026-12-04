# C++11 reservation capacity companion

This bounded, allocation-free core checks half-open intervals against a fixed capacity. It is a portable algorithm companion, not a replacement for the Python SQLite transaction service: it has no persistence, owner identity, expiry, idempotency receipts or concurrency control.

Build: `cmake -S cpp -B build -DCMAKE_BUILD_TYPE=Debug && cmake --build build && ctest --test-dir build`.

Inputs must use one consistent monotonic coordinate system and intervals must not cross its wrap boundary. The fixed limit is 32 reservations. The caller must authenticate owners and serialize mutations. Host-tested code only; no board I/O or hardware safety claim.
