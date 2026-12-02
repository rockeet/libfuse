/*
  FUSE: Filesystem in Userspace

  This program can be distributed under the terms of the GNU GPLv2.
  See the file COPYING.
*/

#ifndef TAILING_FUSE_IOCTL_H_
#define TAILING_FUSE_IOCTL_H_

/*
 * Private ioctl protocol of the tailing-read passthrough filesystem
 * (example/passthrough_hp.cc):
 *
 *     ioctl(fd, IOCTL_FUSE_TAILING_READ_ON, 0)
 *     ioctl(fd, IOCTL_FUSE_TAILING_READ_OFF, 0)
 *
 * ON/OFF set the per-open-file blocking mode.  It is off by default, so
 * ordinary reads (for example a recovery pass that reads to EOF) return
 * immediately even when the file has an open writer.  Only readers that
 * explicitly turn it on block at EOF when they reach the writer's position.
 * Turning it off also wakes readers already waiting on that file, so a stop
 * path can just disable blocking instead of issuing a separate wake.  The
 * setting persists until it is changed again or the file is closed.  The
 * daemon's --tailing-read-timeout still has to be non-zero for blocking to
 * happen.
 *
 * The commands are plain 32-bit constants on purpose: this header is the
 * client-facing interface and must not depend on <sys/ioctl.h> or _IO().
 *
 * Portability: in every Linux ioctl layout the low 16 bits encode
 * (type << 8) | number, while direction and size live above bit 15.  A
 * value below 0x10000 therefore decodes as direction NONE, size 0 with the
 * same type/number on all architectures, including the asm-generic layouts
 * used by x86, arm, arm64 and riscv, and the legacy mips/powerpc/sparc/
 * alpha layouts.  Both ends must use this literal; do not mix it with a
 * per-architecture _IO() expression.
 *
 * The type is deliberately private/unregistered.  Do not pick a number that
 * common file ioctls use (for example _IO('T', 0x01) is TCGETS).
 */
#define IOCTL_FUSE_TAILING_READ_ON 0xED02u
#define IOCTL_FUSE_TAILING_READ_OFF 0xED03u

#endif  /* TAILING_FUSE_IOCTL_H_ */
