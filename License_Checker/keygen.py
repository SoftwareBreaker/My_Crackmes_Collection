username = b"SoftwareBreaker" + b"\x00" * (32 - len("SoftwareBreaker"))
magic = b"\x4B\x49\x52\x41"
pattern = b"P@s$w0r(|12345"

checksum = sum(username[i] ^ pattern[i % 14] for i in range(len("SoftwareBreaker"))) & 0xFF

with open("license.key", "wb") as f:
    f.write(username + magic + bytes([checksum]))
