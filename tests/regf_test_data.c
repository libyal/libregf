/*
 * Synthetic REGF test data generators
 *
 * Copyright (C) 2009-2026, Joachim Metz <joachim.metz@gmail.com>
 *
 * Refer to AUTHORS for acknowledgements.
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Lesser General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */

#include <common.h>
#include <byte_stream.h>
#include <file_stream.h>
#include <memory.h>
#include <narrow_string.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "regf_test_data.h"

/* Computes the REGF header XOR-32 checksum over the first 508 bytes
 */
static uint32_t regf_test_data_calculate_header_checksum(
                 const uint8_t *data )
{
	size_t data_offset = 0;
	uint32_t checksum  = 0;
	uint32_t value_32  = 0;

	for( data_offset = 0;
	     data_offset < 508;
	     data_offset += 4 )
	{
		byte_stream_copy_to_uint32_little_endian(
		 &( data[ data_offset ] ),
		 value_32 );

		checksum ^= value_32;
	}
	if( checksum == 0xffffffffUL )
	{
		checksum = 0xfffffffeUL;
	}
	else if( checksum == 0 )
	{
		checksum = 1;
	}
	return( checksum );
}

/* Computes the REGF lh sub-key name hash for an ASCII string
 */
static uint32_t regf_test_data_calculate_lh_hash(
                 const char *name )
{
	size_t index  = 0;
	uint32_t hash = 0;
	uint8_t ch    = 0;

	while( name[ index ] != 0 )
	{
		ch = (uint8_t) name[ index ];

		if( ( ch >= 'a' )
		 && ( ch <= 'z' ) )
		{
			ch -= 32;
		}
		hash *= 37;
		hash += (uint32_t) ch;

		index++;
	}
	return( hash );
}

/* Writes a cell size header (negative for allocated, positive for unallocated)
 */
static void regf_test_data_write_cell_size(
             uint8_t *hive_bins,
             uint32_t cell_offset,
             uint32_t cell_size,
             int is_allocated )
{
	uint32_t raw_size = 0;

	if( is_allocated != 0 )
	{
		raw_size = (uint32_t) ( -(int32_t) cell_size );
	}
	else
	{
		raw_size = cell_size;
	}
	byte_stream_copy_from_uint32_little_endian(
	 &( hive_bins[ cell_offset ] ),
	 raw_size );
}

/* Writes a UTF-16LE encoded ASCII string into a buffer
 */
static size_t regf_test_data_write_utf16le(
               uint8_t *buffer,
               const char *ascii_string,
               size_t ascii_length )
{
	size_t index = 0;

	for( index = 0;
	     index < ascii_length;
	     index++ )
	{
		buffer[ index * 2 ]       = (uint8_t) ascii_string[ index ];
		buffer[ ( index * 2 ) + 1 ] = 0;
	}
	return( ascii_length * 2 );
}

/* Writes a named key (nk) cell
 */
static void regf_test_data_write_nk(
             uint8_t *hive_bins,
             uint32_t cell_offset,
             uint32_t cell_size,
             uint16_t flags,
             uint64_t last_written_time,
             uint32_t parent_offset,
             uint32_t number_of_sub_keys,
             uint32_t sub_keys_list_offset,
             uint32_t number_of_values,
             uint32_t values_list_offset,
             uint32_t security_key_offset,
             uint32_t class_name_offset,
             uint16_t class_name_size,
             const char *name,
             int is_ascii_name )
{
	uint8_t *nk        = NULL;
	size_t name_length = 0;
	uint16_t name_size = 0;

	regf_test_data_write_cell_size(
	 hive_bins,
	 cell_offset,
	 cell_size,
	 1 );

	nk = &( hive_bins[ cell_offset + 4 ] );

	nk[ 0 ] = 'n';
	nk[ 1 ] = 'k';

	byte_stream_copy_from_uint16_little_endian(
	 &( nk[ 2 ] ),
	 flags );
	byte_stream_copy_from_uint64_little_endian(
	 &( nk[ 4 ] ),
	 last_written_time );
	byte_stream_copy_from_uint32_little_endian(
	 &( nk[ 16 ] ),
	 parent_offset );
	byte_stream_copy_from_uint32_little_endian(
	 &( nk[ 20 ] ),
	 number_of_sub_keys );
	byte_stream_copy_from_uint32_little_endian(
	 &( nk[ 28 ] ),
	 sub_keys_list_offset );
	byte_stream_copy_from_uint32_little_endian(
	 &( nk[ 32 ] ),
	 0xffffffffUL );
	byte_stream_copy_from_uint32_little_endian(
	 &( nk[ 36 ] ),
	 number_of_values );
	byte_stream_copy_from_uint32_little_endian(
	 &( nk[ 40 ] ),
	 values_list_offset );
	byte_stream_copy_from_uint32_little_endian(
	 &( nk[ 44 ] ),
	 security_key_offset );
	byte_stream_copy_from_uint32_little_endian(
	 &( nk[ 48 ] ),
	 class_name_offset );

	name_length = narrow_string_length(
	               name );

	if( is_ascii_name != 0 )
	{
		name_size = (uint16_t) name_length;

		memory_copy(
		 &( nk[ 76 ] ),
		 name,
		 name_length );
	}
	else
	{
		name_size = (uint16_t) regf_test_data_write_utf16le(
		                        &( nk[ 76 ] ),
		                        name,
		                        name_length );
	}
	byte_stream_copy_from_uint16_little_endian(
	 &( nk[ 72 ] ),
	 name_size );
	byte_stream_copy_from_uint16_little_endian(
	 &( nk[ 74 ] ),
	 class_name_size );
}

/* Writes a value key (vk) cell
 */
static void regf_test_data_write_vk(
             uint8_t *hive_bins,
             uint32_t cell_offset,
             uint32_t cell_size,
             const char *name,
             int is_ascii_name,
             uint32_t data_size,
             uint32_t data_offset,
             uint32_t value_type )
{
	uint8_t *vk        = NULL;
	size_t name_length = 0;
	uint16_t flags     = 0;
	uint16_t name_size = 0;

	regf_test_data_write_cell_size(
	 hive_bins,
	 cell_offset,
	 cell_size,
	 1 );

	vk = &( hive_bins[ cell_offset + 4 ] );

	vk[ 0 ] = 'v';
	vk[ 1 ] = 'k';

	if( name != NULL )
	{
		name_length = narrow_string_length(
		               name );

		if( is_ascii_name != 0 )
		{
			flags     = 0x0001;
			name_size = (uint16_t) name_length;

			memory_copy(
			 &( vk[ 20 ] ),
			 name,
			 name_length );
		}
		else
		{
			flags     = 0x0000;
			name_size = (uint16_t) regf_test_data_write_utf16le(
			                        &( vk[ 20 ] ),
			                        name,
			                        name_length );
		}
	}
	byte_stream_copy_from_uint16_little_endian(
	 &( vk[ 2 ] ),
	 name_size );
	byte_stream_copy_from_uint32_little_endian(
	 &( vk[ 4 ] ),
	 data_size );
	byte_stream_copy_from_uint32_little_endian(
	 &( vk[ 8 ] ),
	 data_offset );
	byte_stream_copy_from_uint32_little_endian(
	 &( vk[ 12 ] ),
	 value_type );
	byte_stream_copy_from_uint16_little_endian(
	 &( vk[ 16 ] ),
	 flags );
}

/* Generates a complete synthetic REGF registry hive image
 * Layout (28672 bytes = 0x7000):
 *   0x0000..0x0fff: REGF file header (v1.5, valid checksum, root=0x0020, hive_bins_size=0x6000)
 *   0x1000..0x1fff: Hive bin 0 (offset 0x0000, size 0x1000)
 *   0x2000..0x6fff: Hive bin 1 (offset 0x1000, size 0x5000, holds db large value data)
 * Returns a newly allocated buffer or NULL on error
 */
uint8_t *regf_test_data_generate_hive(
          size_t *data_size )
{
	uint8_t *data       = NULL;
	uint8_t *hive_bins  = NULL;
	uint8_t *cell       = NULL;
	size_t total_size   = 28672;
	size_t index        = 0;
	uint32_t checksum   = 0;
	uint32_t hash       = 0;
	uint64_t qword_val  = 0x0123456789abcdefULL;
	uint64_t timestamp  = 0x01d0000000000000ULL;

	if( data_size == NULL )
	{
		return( NULL );
	}
	data = (uint8_t *) memory_allocate(
	                    total_size );

	if( data == NULL )
	{
		return( NULL );
	}
	if( memory_set(
	     data,
	     0,
	     total_size ) == NULL )
	{
		memory_free(
		 data );

		return( NULL );
	}
	/* File header (0x0000..0x0fff)
	 */
	data[ 0 ] = 'r';
	data[ 1 ] = 'e';
	data[ 2 ] = 'g';
	data[ 3 ] = 'f';

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 4 ] ),
	 1 );
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 8 ] ),
	 1 );
	byte_stream_copy_from_uint64_little_endian(
	 &( data[ 12 ] ),
	 timestamp );
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 20 ] ),
	 1 );
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 24 ] ),
	 5 );
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 28 ] ),
	 0 );
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 36 ] ),
	 0x0020 );
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 40 ] ),
	 0x6000 );

	checksum = regf_test_data_calculate_header_checksum(
	            data );

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 508 ] ),
	 checksum );

	hive_bins = &( data[ 4096 ] );

	/* Hive bin 0 header (offset 0x0000, size 0x1000)
	 */
	hive_bins[ 0 ] = 'h';
	hive_bins[ 1 ] = 'b';
	hive_bins[ 2 ] = 'i';
	hive_bins[ 3 ] = 'n';

	byte_stream_copy_from_uint32_little_endian(
	 &( hive_bins[ 4 ] ),
	 0x0000 );
	byte_stream_copy_from_uint32_little_endian(
	 &( hive_bins[ 8 ] ),
	 0x1000 );

	/* 0x0020 (size 0x60): Root named key "Root"
	 * 2 sub keys via ri (0x0080) -> lh (0x00a0)
	 * 10 values via values list (0x0100)
	 * security key at 0x0200, class name at 0x0280 ("RootClass", 18 bytes)
	 */
	regf_test_data_write_nk(
	 hive_bins,
	 0x0020,
	 0x0060,
	 0x002c,
	 timestamp,
	 0xffffffffUL,
	 2,
	 0x0080,
	 10,
	 0x0100,
	 0x0200,
	 0x0280,
	 18,
	 "Root",
	 1 );

	/* 0x0080 (size 0x20): ri index root -> lh at 0x00a0
	 */
	regf_test_data_write_cell_size(
	 hive_bins,
	 0x0080,
	 0x0020,
	 1 );
	cell      = &( hive_bins[ 0x0084 ] );
	cell[ 0 ] = 'r';
	cell[ 1 ] = 'i';
	byte_stream_copy_from_uint16_little_endian(
	 &( cell[ 2 ] ),
	 1 );
	byte_stream_copy_from_uint32_little_endian(
	 &( cell[ 4 ] ),
	 0x00a0 );

	/* 0x00a0 (size 0x60): lh hash leaf -> Software (0x0300), System (0x0380)
	 */
	regf_test_data_write_cell_size(
	 hive_bins,
	 0x00a0,
	 0x0060,
	 1 );
	cell      = &( hive_bins[ 0x00a4 ] );
	cell[ 0 ] = 'l';
	cell[ 1 ] = 'h';
	byte_stream_copy_from_uint16_little_endian(
	 &( cell[ 2 ] ),
	 2 );
	hash = regf_test_data_calculate_lh_hash(
	        "Software" );
	byte_stream_copy_from_uint32_little_endian(
	 &( cell[ 4 ] ),
	 0x0300 );
	byte_stream_copy_from_uint32_little_endian(
	 &( cell[ 8 ] ),
	 hash );
	hash = regf_test_data_calculate_lh_hash(
	        "System" );
	byte_stream_copy_from_uint32_little_endian(
	 &( cell[ 12 ] ),
	 0x0380 );
	byte_stream_copy_from_uint32_little_endian(
	 &( cell[ 16 ] ),
	 hash );

	/* 0x0100 (size 0x100): Values list for Root (10 offsets)
	 */
	regf_test_data_write_cell_size(
	 hive_bins,
	 0x0100,
	 0x0100,
	 1 );
	cell = &( hive_bins[ 0x0104 ] );
	for( index = 0;
	     index < 10;
	     index++ )
	{
		byte_stream_copy_from_uint32_little_endian(
		 &( cell[ index * 4 ] ),
		 (uint32_t) ( 0x0400 + ( index * 0x40 ) ) );
	}
	/* 0x0200 (size 0x80): Security key (sk) with minimal 20-byte self-relative SD
	 */
	regf_test_data_write_cell_size(
	 hive_bins,
	 0x0200,
	 0x0080,
	 1 );
	cell      = &( hive_bins[ 0x0204 ] );
	cell[ 0 ] = 's';
	cell[ 1 ] = 'k';
	byte_stream_copy_from_uint32_little_endian(
	 &( cell[ 4 ] ),
	 0x0200 );
	byte_stream_copy_from_uint32_little_endian(
	 &( cell[ 8 ] ),
	 0x0200 );
	byte_stream_copy_from_uint32_little_endian(
	 &( cell[ 12 ] ),
	 2 );
	byte_stream_copy_from_uint32_little_endian(
	 &( cell[ 16 ] ),
	 20 );
	/* Minimal Windows NT Security Descriptor (revision=1, control=0x8004 SE_SELF_RELATIVE|SE_DACL_PRESENT)
	 */
	cell[ 20 ] = 0x01;
	cell[ 21 ] = 0x00;
	cell[ 22 ] = 0x04;
	cell[ 23 ] = 0x80;

	/* 0x0280 (size 0x80): Class name "RootClass" (UTF-16LE, 18 bytes)
	 */
	regf_test_data_write_cell_size(
	 hive_bins,
	 0x0280,
	 0x0080,
	 1 );
	regf_test_data_write_utf16le(
	 &( hive_bins[ 0x0284 ] ),
	 "RootClass",
	 9 );

	/* 0x0300 (size 0x80): Subkey "Software" (ASCII name)
	 * 1 subkey via lf (0x0700), 2 values via list (0x0760)
	 */
	regf_test_data_write_nk(
	 hive_bins,
	 0x0300,
	 0x0080,
	 0x0020,
	 timestamp,
	 0x0020,
	 1,
	 0x0700,
	 2,
	 0x0760,
	 0x0200,
	 0xffffffffUL,
	 0,
	 "Software",
	 1 );

	/* 0x0380 (size 0x80): Subkey "System" (UTF-16LE name, flags=0)
	 * 1 subkey via li (0x0740), 0 values
	 */
	regf_test_data_write_nk(
	 hive_bins,
	 0x0380,
	 0x0080,
	 0x0000,
	 timestamp,
	 0x0020,
	 1,
	 0x0740,
	 0,
	 0xffffffffUL,
	 0x0200,
	 0xffffffffUL,
	 0,
	 "System",
	 0 );

	/* 0x0400..0x06ff: 10 values on Root (each 0x40 bytes)
	 */
	/* v0: Default unnamed REG_SZ "Default" (16 bytes at 0x0900)
	 */
	regf_test_data_write_vk(
	 hive_bins,
	 0x0400,
	 0x0040,
	 NULL,
	 1,
	 16,
	 0x0900,
	 1 );
	/* v1: "StrVal" REG_SZ "Hello" (12 bytes at 0x0940)
	 */
	regf_test_data_write_vk(
	 hive_bins,
	 0x0440,
	 0x0040,
	 "StrVal",
	 1,
	 12,
	 0x0940,
	 1 );
	/* v2: "ExpVal" REG_EXPAND_SZ "%PATH%" (14 bytes at 0x0980)
	 */
	regf_test_data_write_vk(
	 hive_bins,
	 0x0480,
	 0x0040,
	 "ExpVal",
	 1,
	 14,
	 0x0980,
	 2 );
	/* v3: "BinVal" REG_BINARY 6 bytes at 0x09c0
	 */
	regf_test_data_write_vk(
	 hive_bins,
	 0x04c0,
	 0x0040,
	 "BinVal",
	 1,
	 6,
	 0x09c0,
	 3 );
	/* v4: "DwordLE" REG_DWORD 0x12345678 (resident inline)
	 */
	regf_test_data_write_vk(
	 hive_bins,
	 0x0500,
	 0x0040,
	 "DwordLE",
	 1,
	 0x80000004UL,
	 0x12345678UL,
	 4 );
	/* v5: "DwordBE" REG_DWORD_BIG_ENDIAN 0x12345678 (resident inline: bytes 12 34 56 78 = LE uint32 0x78563412)
	 */
	regf_test_data_write_vk(
	 hive_bins,
	 0x0540,
	 0x0040,
	 "DwordBE",
	 1,
	 0x80000004UL,
	 0x78563412UL,
	 5 );
	/* v6: "MultiStr" REG_MULTI_SZ "One\0Two\0\0" (18 bytes at 0x0a00)
	 */
	regf_test_data_write_vk(
	 hive_bins,
	 0x0580,
	 0x0040,
	 "MultiStr",
	 1,
	 18,
	 0x0a00,
	 7 );
	/* v7: "QwordLE" REG_QWORD 0x0123456789abcdef (8 bytes at 0x0a40)
	 */
	regf_test_data_write_vk(
	 hive_bins,
	 0x05c0,
	 0x0040,
	 "QwordLE",
	 1,
	 8,
	 0x0a40,
	 11 );
	/* v8: "UndefVal" REG_NONE empty
	 */
	regf_test_data_write_vk(
	 hive_bins,
	 0x0600,
	 0x0040,
	 "UndefVal",
	 1,
	 0,
	 0xffffffffUL,
	 0 );
	/* v9: "SymLink" REG_LINK "\\Registry\\Machine" (36 bytes at 0x0a80)
	 */
	regf_test_data_write_vk(
	 hive_bins,
	 0x0640,
	 0x0040,
	 "SymLink",
	 1,
	 36,
	 0x0a80,
	 6 );
	/* 0x0680 (size 0x80): padding allocated cell
	 */
	regf_test_data_write_cell_size(
	 hive_bins,
	 0x0680,
	 0x0080,
	 0 );

	/* 0x0700 (size 0x40): lf fast leaf -> Child (0x0780)
	 */
	regf_test_data_write_cell_size(
	 hive_bins,
	 0x0700,
	 0x0040,
	 1 );
	cell      = &( hive_bins[ 0x0704 ] );
	cell[ 0 ] = 'l';
	cell[ 1 ] = 'f';
	byte_stream_copy_from_uint16_little_endian(
	 &( cell[ 2 ] ),
	 1 );
	byte_stream_copy_from_uint32_little_endian(
	 &( cell[ 4 ] ),
	 0x0780 );
	cell[ 8 ]  = 'C';
	cell[ 9 ]  = 'h';
	cell[ 10 ] = 'i';
	cell[ 11 ] = 'l';

	/* 0x0740 (size 0x20): li index leaf -> LeafKey (0x0800)
	 */
	regf_test_data_write_cell_size(
	 hive_bins,
	 0x0740,
	 0x0020,
	 1 );
	cell      = &( hive_bins[ 0x0744 ] );
	cell[ 0 ] = 'l';
	cell[ 1 ] = 'i';
	byte_stream_copy_from_uint16_little_endian(
	 &( cell[ 2 ] ),
	 1 );
	byte_stream_copy_from_uint32_little_endian(
	 &( cell[ 4 ] ),
	 0x0800 );

	/* 0x0760 (size 0x20): Values list for Software (2 offsets: 0x0880, 0x08c0)
	 */
	regf_test_data_write_cell_size(
	 hive_bins,
	 0x0760,
	 0x0020,
	 1 );
	cell = &( hive_bins[ 0x0764 ] );
	byte_stream_copy_from_uint32_little_endian(
	 &( cell[ 0 ] ),
	 0x0880 );
	byte_stream_copy_from_uint32_little_endian(
	 &( cell[ 4 ] ),
	 0x08c0 );

	/* 0x0780 (size 0x80): Subkey "Child" (4 values via list at 0x0b00)
	 */
	regf_test_data_write_nk(
	 hive_bins,
	 0x0780,
	 0x0080,
	 0x0020,
	 timestamp,
	 0x0300,
	 0,
	 0xffffffffUL,
	 4,
	 0x0b00,
	 0x0200,
	 0xffffffffUL,
	 0,
	 "Child",
	 1 );

	/* 0x0800 (size 0x80): Subkey "LeafKey" (1 empty REG_SZ value via list at 0x0c20)
	 */
	regf_test_data_write_nk(
	 hive_bins,
	 0x0800,
	 0x0080,
	 0x0020,
	 timestamp,
	 0x0380,
	 0,
	 0xffffffffUL,
	 1,
	 0x0c20,
	 0x0200,
	 0xffffffffUL,
	 0,
	 "LeafKey",
	 1 );

	/* 0x0880 (size 0x40): "BigData" REG_BINARY 16400 bytes via db at 0x1020
	 */
	regf_test_data_write_vk(
	 hive_bins,
	 0x0880,
	 0x0040,
	 "BigData",
	 1,
	 16400,
	 0x1020,
	 3 );

	/* 0x08c0 (size 0x40): "UVal" (UTF-16LE name, flags=0) REG_SZ resident "A\0" (4 bytes)
	 */
	regf_test_data_write_vk(
	 hive_bins,
	 0x08c0,
	 0x0040,
	 "UVal",
	 0,
	 0x80000004UL,
	 0x00000041UL,
	 1 );

	/* 0x0900 (size 0x40): "Default\0" UTF-16LE
	 */
	regf_test_data_write_cell_size(
	 hive_bins,
	 0x0900,
	 0x0040,
	 1 );
	regf_test_data_write_utf16le(
	 &( hive_bins[ 0x0904 ] ),
	 "Default",
	 8 );

	/* 0x0940 (size 0x40): "Hello\0" UTF-16LE
	 */
	regf_test_data_write_cell_size(
	 hive_bins,
	 0x0940,
	 0x0040,
	 1 );
	regf_test_data_write_utf16le(
	 &( hive_bins[ 0x0944 ] ),
	 "Hello",
	 6 );

	/* 0x0980 (size 0x40): "%PATH%\0" UTF-16LE
	 */
	regf_test_data_write_cell_size(
	 hive_bins,
	 0x0980,
	 0x0040,
	 1 );
	regf_test_data_write_utf16le(
	 &( hive_bins[ 0x0984 ] ),
	 "%PATH%",
	 7 );

	/* 0x09c0 (size 0x40): binary data { 0xde, 0xad, 0xbe, 0xef, 0x01, 0x02 }
	 */
	regf_test_data_write_cell_size(
	 hive_bins,
	 0x09c0,
	 0x0040,
	 1 );
	hive_bins[ 0x09c4 ] = 0xde;
	hive_bins[ 0x09c5 ] = 0xad;
	hive_bins[ 0x09c6 ] = 0xbe;
	hive_bins[ 0x09c7 ] = 0xef;
	hive_bins[ 0x09c8 ] = 0x01;
	hive_bins[ 0x09c9 ] = 0x02;

	/* 0x0a00 (size 0x40): multi-string "One\0Two\0\0" UTF-16LE (18 bytes)
	 */
	regf_test_data_write_cell_size(
	 hive_bins,
	 0x0a00,
	 0x0040,
	 1 );
	regf_test_data_write_utf16le(
	 &( hive_bins[ 0x0a04 ] ),
	 "One",
	 4 );
	regf_test_data_write_utf16le(
	 &( hive_bins[ 0x0a04 + 8 ] ),
	 "Two",
	 4 );
	hive_bins[ 0x0a04 + 16 ] = 0;
	hive_bins[ 0x0a04 + 17 ] = 0;

	/* 0x0a40 (size 0x40): 64-bit LE integer 0x0123456789abcdef
	 */
	regf_test_data_write_cell_size(
	 hive_bins,
	 0x0a40,
	 0x0040,
	 1 );
	byte_stream_copy_from_uint64_little_endian(
	 &( hive_bins[ 0x0a44 ] ),
	 qword_val );

	/* 0x0a80 (size 0x80): "\\Registry\\Machine\0" UTF-16LE (36 bytes)
	 */
	regf_test_data_write_cell_size(
	 hive_bins,
	 0x0a80,
	 0x0080,
	 1 );
	regf_test_data_write_utf16le(
	 &( hive_bins[ 0x0a84 ] ),
	 "\\Registry\\Machine",
	 18 );

	/* 0x0b00 (size 0x20): Values list for Child (4 offsets: 0x0b20, 0x0b60, 0x0ba0, 0x0be0)
	 */
	regf_test_data_write_cell_size(
	 hive_bins,
	 0x0b00,
	 0x0020,
	 1 );
	cell = &( hive_bins[ 0x0b04 ] );
	byte_stream_copy_from_uint32_little_endian(
	 &( cell[ 0 ] ),
	 0x0b20 );
	byte_stream_copy_from_uint32_little_endian(
	 &( cell[ 4 ] ),
	 0x0b60 );
	byte_stream_copy_from_uint32_little_endian(
	 &( cell[ 8 ] ),
	 0x0ba0 );
	byte_stream_copy_from_uint32_little_endian(
	 &( cell[ 12 ] ),
	 0x0be0 );

	/* 0x0b20 (size 0x40): "ResList" REG_RESOURCE_LIST (type 8, resident 4 bytes)
	 */
	regf_test_data_write_vk(
	 hive_bins,
	 0x0b20,
	 0x0040,
	 "ResList",
	 1,
	 0x80000004UL,
	 0x01020304UL,
	 8 );

	/* 0x0b60 (size 0x40): "FullRes" REG_FULL_RESOURCE_DESCRIPTOR (type 9, resident 4 bytes)
	 */
	regf_test_data_write_vk(
	 hive_bins,
	 0x0b60,
	 0x0040,
	 "FullRes",
	 1,
	 0x80000004UL,
	 0x05060708UL,
	 9 );

	/* 0x0ba0 (size 0x40): "ReqList" REG_RESOURCE_REQUIREMENTS_LIST (type 10, resident 4 bytes)
	 */
	regf_test_data_write_vk(
	 hive_bins,
	 0x0ba0,
	 0x0040,
	 "ReqList",
	 1,
	 0x80000004UL,
	 0x090a0b0cUL,
	 10 );

	/* 0x0be0 (size 0x40): "UnkType" unknown type 99 (resident 4 bytes)
	 */
	regf_test_data_write_vk(
	 hive_bins,
	 0x0be0,
	 0x0040,
	 "UnkType",
	 1,
	 0x80000004UL,
	 0x0d0e0f10UL,
	 99 );

	/* 0x0c20 (size 0x20): Values list for LeafKey (1 offset: 0x0c40)
	 */
	regf_test_data_write_cell_size(
	 hive_bins,
	 0x0c20,
	 0x0020,
	 1 );
	byte_stream_copy_from_uint32_little_endian(
	 &( hive_bins[ 0x0c24 ] ),
	 0x0c40 );

	/* 0x0c40 (size 0x40): "EmptyStr" REG_SZ resident 2 bytes (NUL UTF-16LE)
	 */
	regf_test_data_write_vk(
	 hive_bins,
	 0x0c40,
	 0x0040,
	 "EmptyStr",
	 1,
	 0x80000002UL,
	 0x00000000UL,
	 1 );

	/* 0x0c80..0x1000: Unallocated trailing cell in Hive bin 0
	 */
	regf_test_data_write_cell_size(
	 hive_bins,
	 0x0c80,
	 0x0380,
	 0 );

	/* Hive bin 1 header (offset 0x1000, size 0x5000)
	 */
	hive_bins[ 0x1000 ] = 'h';
	hive_bins[ 0x1001 ] = 'b';
	hive_bins[ 0x1002 ] = 'i';
	hive_bins[ 0x1003 ] = 'n';

	byte_stream_copy_from_uint32_little_endian(
	 &( hive_bins[ 0x1004 ] ),
	 0x1000 );
	byte_stream_copy_from_uint32_little_endian(
	 &( hive_bins[ 0x1008 ] ),
	 0x5000 );

	/* 0x1020 (size 0x18): db data block key (2 segments, list at 0x1038)
	 */
	regf_test_data_write_cell_size(
	 hive_bins,
	 0x1020,
	 0x0018,
	 1 );
	cell      = &( hive_bins[ 0x1024 ] );
	cell[ 0 ] = 'd';
	cell[ 1 ] = 'b';
	byte_stream_copy_from_uint16_little_endian(
	 &( cell[ 2 ] ),
	 2 );
	byte_stream_copy_from_uint32_little_endian(
	 &( cell[ 4 ] ),
	 0x1038 );

	/* 0x1038 (size 0x18): db segment list (0x1050, 0x5030)
	 */
	regf_test_data_write_cell_size(
	 hive_bins,
	 0x1038,
	 0x0018,
	 1 );
	cell = &( hive_bins[ 0x103c ] );
	byte_stream_copy_from_uint32_little_endian(
	 &( cell[ 0 ] ),
	 0x1050 );
	byte_stream_copy_from_uint32_little_endian(
	 &( cell[ 4 ] ),
	 0x5030 );

	/* 0x1050 (size 0x3fe0 = 16352): Segment 0 (16344 bytes payload)
	 */
	regf_test_data_write_cell_size(
	 hive_bins,
	 0x1050,
	 0x3fe0,
	 1 );
	for( index = 0;
	     index < 16344;
	     index++ )
	{
		hive_bins[ 0x1054 + index ] = (uint8_t) ( index & 0xff );
	}
	/* 0x5030 (size 0x40 = 64): Segment 1 (56 bytes payload)
	 */
	regf_test_data_write_cell_size(
	 hive_bins,
	 0x5030,
	 0x0040,
	 1 );
	for( index = 0;
	     index < 56;
	     index++ )
	{
		hive_bins[ 0x5034 + index ] = (uint8_t) ( ( index + 0x55 ) & 0xff );
	}
	/* 0x5070..0x6000: Unallocated trailing cell in Hive bin 1
	 */
	regf_test_data_write_cell_size(
	 hive_bins,
	 0x5070,
	 0x0f90,
	 0 );

	*data_size = total_size;

	return( data );
}

/* Generates a minimal REGF transaction log image with a DIRT dirty vector
 * Returns a newly allocated buffer or NULL on error
 */
uint8_t *regf_test_data_generate_transaction_log(
          size_t *data_size )
{
	uint8_t *data     = NULL;
	size_t total_size = 4096;
	uint32_t checksum = 0;

	if( data_size == NULL )
	{
		return( NULL );
	}
	data = (uint8_t *) memory_allocate(
	                    total_size );

	if( data == NULL )
	{
		return( NULL );
	}
	if( memory_set(
	     data,
	     0,
	     total_size ) == NULL )
	{
		memory_free(
		 data );

		return( NULL );
	}
	data[ 0 ] = 'r';
	data[ 1 ] = 'e';
	data[ 2 ] = 'g';
	data[ 3 ] = 'f';

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 4 ] ),
	 1 );
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 8 ] ),
	 1 );
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 20 ] ),
	 1 );
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 24 ] ),
	 5 );
	/* LIBREGF_FILE_TYPE_TRANSACTION_LOG1 = 1
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 28 ] ),
	 1 );
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 40 ] ),
	 0x1000 );

	checksum = regf_test_data_calculate_header_checksum(
	            data );

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 508 ] ),
	 checksum );

	/* Dirty vector at offset 512
	 */
	data[ 512 ] = 'D';
	data[ 513 ] = 'I';
	data[ 514 ] = 'R';
	data[ 515 ] = 'T';

	*data_size = total_size;

	return( data );
}

/* Writes a buffer to a file on disk
 * Returns 1 if successful or -1 on error
 */
int regf_test_data_write_file(
     const char *filename,
     const uint8_t *data,
     size_t data_size )
{
	FILE *stream       = NULL;
	size_t write_count = 0;

	if( ( filename == NULL )
	 || ( data == NULL ) )
	{
		return( -1 );
	}
	stream = file_stream_open(
	          filename,
	          "wb" );

	if( stream == NULL )
	{
		return( -1 );
	}
	write_count = file_stream_write(
	               stream,
	               data,
	               data_size );

	if( file_stream_close(
	     stream ) != 0 )
	{
		return( -1 );
	}
	if( write_count != data_size )
	{
		return( -1 );
	}
	return( 1 );
}
