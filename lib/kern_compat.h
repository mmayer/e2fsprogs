/*
 * kern_compat.h - declare structs and constants unavailable in older kernels
 *
 * The definitions in this file were taken straight from linux/fsverity.h. The
 * "#ifdef __KERNEL" directives have been removed.
 */

/*
 * Introduced into the kernel by
 *     commit bde493349025ca0559e2fff88592935af3b8df19
 *     Author: Eric Biggers <ebiggers@google.com>
 *     Date:   Fri Nov 13 13:19:18 2020 -0800
 *
 *     fs-verity: move structs needed for file signing to UAPI header
 * for Linux 5.11.
 */
#ifndef HAVE_FSVERITY_DESCRIPTOR
struct fsverity_descriptor {
	__u8 version;		/* must be 1 */
	__u8 hash_algorithm;	/* Merkle tree hash algorithm */
	__u8 log_blocksize;	/* log2 of size of data and tree blocks */
	__u8 salt_size;		/* size of salt in bytes; 0 if none */
	__le32 __reserved_0x04;	/* must be 0 */
	__le64 data_size;	/* size of file the Merkle tree is built over */
	__u8 root_hash[64];	/* Merkle tree root hash */
	__u8 salt[32];		/* salt prepended to each hashed block */
	__u8 __reserved[144];	/* must be 0's */
};
#endif

/*
 * Introduced into the kernel by
 *     commit e17fe6579de023725ec22a16965e9099e4a05ac9
 *     Author: Eric Biggers <ebiggers@google.com>
 *     Date:   Fri Jan 15 10:18:16 2021 -0800
 *
 *     fs-verity: add FS_IOC_READ_VERITY_METADATA ioctl
 * for Linux 5.12.
 */
#ifndef HAVE_FSVERITY_READ_METADATA_ARG
struct fsverity_read_metadata_arg {
	__u64 metadata_type;
	__u64 offset;
	__u64 length;
	__u64 buf_ptr;
	__u64 __reserved;
};
#endif

#ifndef FS_VERITY_METADATA_TYPE_MERKLE_TREE
#define FS_VERITY_METADATA_TYPE_MERKLE_TREE	1
#endif
#ifndef FS_VERITY_METADATA_TYPE_DESCRIPTOR
#define FS_VERITY_METADATA_TYPE_DESCRIPTOR	2
#endif
#ifndef FS_VERITY_METADATA_TYPE_SIGNATURE
#define FS_VERITY_METADATA_TYPE_SIGNATURE	3
#endif

#ifndef FS_IOC_READ_VERITY_METADATA
#define FS_IOC_READ_VERITY_METADATA \
	_IOWR('f', 135, struct fsverity_read_metadata_arg)
#endif
