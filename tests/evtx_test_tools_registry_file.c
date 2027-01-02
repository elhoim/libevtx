/*
 * Tools registry_file type test program
 *
 * Copyright (C) 2011-2026, Joachim Metz <joachim.metz@gmail.com>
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
#include <system_string.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "evtx_test_data.h"
#include "evtx_test_libcerror.h"
#include "evtx_test_macros.h"
#include "evtx_test_memory.h"
#include "evtx_test_unused.h"

#include "../evtxtools/registry_file.h"

/* Tests the registry_file_initialize function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_registry_file_initialize(
     void )
{
	libcerror_error_t *error        = NULL;
	registry_file_t *registry_file  = NULL;
	int result                      = 0;

#if defined( HAVE_EVTX_TEST_MEMORY )
	int number_of_malloc_fail_tests = 1;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = registry_file_initialize(
	          &registry_file,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "registry_file",
	 registry_file );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = registry_file_free(
	          &registry_file,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "registry_file",
	 registry_file );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = registry_file_initialize(
	          NULL,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	registry_file = (registry_file_t *) 0x12345678UL;

	result = registry_file_initialize(
	          &registry_file,
	          &error );

	registry_file = NULL;

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_EVTX_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test registry_file_initialize with malloc failing
		 */
		evtx_test_malloc_attempts_before_fail = test_number;

		result = registry_file_initialize(
		          &registry_file,
		          &error );

		if( evtx_test_malloc_attempts_before_fail != -1 )
		{
			evtx_test_malloc_attempts_before_fail = -1;

			if( registry_file != NULL )
			{
				registry_file_free(
				 &registry_file,
				 NULL );
			}
		}
		else
		{
			EVTX_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			EVTX_TEST_ASSERT_IS_NULL(
			 "registry_file",
			 registry_file );

			EVTX_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
	for( test_number = 0;
	     test_number < number_of_memset_fail_tests;
	     test_number++ )
	{
		/* Test registry_file_initialize with memset failing
		 */
		evtx_test_memset_attempts_before_fail = test_number;

		result = registry_file_initialize(
		          &registry_file,
		          &error );

		if( evtx_test_memset_attempts_before_fail != -1 )
		{
			evtx_test_memset_attempts_before_fail = -1;

			if( registry_file != NULL )
			{
				registry_file_free(
				 &registry_file,
				 NULL );
			}
		}
		else
		{
			EVTX_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			EVTX_TEST_ASSERT_IS_NULL(
			 "registry_file",
			 registry_file );

			EVTX_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_EVTX_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( registry_file != NULL )
	{
		registry_file_free(
		 &registry_file,
		 NULL );
	}
	return( 0 );
}

/* Tests the registry_file_free function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_registry_file_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = registry_file_free(
	          NULL,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the registry_file_open function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_registry_file_open(
     void )
{
	libcerror_error_t *error           = NULL;
	registry_file_t *registry_file     = NULL;
	uint8_t *file_data                 = NULL;
	size_t file_data_size              = 0;
	FILE *file_stream                  = NULL;
	size_t fwrite_count                 = 0;
	int fclose_result                  = 0;
	int result                         = 0;

	/* Test error cases
	 */
	result = registry_file_open(
	          NULL,
	          _SYSTEM_STRING( "non_existing_registry_file" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = registry_file_initialize(
	          &registry_file,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "registry_file",
	 registry_file );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = registry_file_open(
	          registry_file,
	          _SYSTEM_STRING( "non_existing_registry_file" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test opening a synthetic registry file
	 */
	file_data = evtx_test_data_generate_registry_file(
	             &file_data_size,
	             &error );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "file_data",
	 file_data );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	file_stream = fopen(
	               "evtx_test_tools_registry_file.hive",
	               "wb" );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	fwrite_count = fwrite(
	                file_data,
	                1,
	                file_data_size,
	                file_stream );

	EVTX_TEST_ASSERT_EQUAL_SIZE(
	 "fwrite_count",
	 fwrite_count,
	 file_data_size );

	fclose_result = fclose(
	                 file_stream );

	file_stream = NULL;

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "fclose_result",
	 fclose_result,
	 0 );

	memory_free(
	 file_data );

	file_data = NULL;

	result = registry_file_open(
	          registry_file,
	          _SYSTEM_STRING( "evtx_test_tools_registry_file.hive" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test opening an already open registry file
	 */
	result = registry_file_open(
	          registry_file,
	          _SYSTEM_STRING( "evtx_test_tools_registry_file.hive" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = registry_file_close(
	          registry_file,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = registry_file_open(
	          registry_file,
	          _SYSTEM_STRING( "evtx_test_tools_registry_file.hive" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = registry_file_close(
	          registry_file,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test opening a synthetic registry file with a root key that has a
	 * single sub key
	 */
	result = registry_file_free(
	          &registry_file,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = registry_file_initialize(
	          &registry_file,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "registry_file",
	 registry_file );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	file_data = evtx_test_data_generate_registry_file_variant(
	             &file_data_size,
	             &error );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "file_data",
	 file_data );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	file_stream = fopen(
	               "evtx_test_tools_registry_file_variant.hive",
	               "wb" );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	fwrite_count = fwrite(
	                file_data,
	                1,
	                file_data_size,
	                file_stream );

	EVTX_TEST_ASSERT_EQUAL_SIZE(
	 "fwrite_count",
	 fwrite_count,
	 file_data_size );

	fclose_result = fclose(
	                 file_stream );

	file_stream = NULL;

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "fclose_result",
	 fclose_result,
	 0 );

	memory_free(
	 file_data );

	file_data = NULL;

	result = registry_file_open(
	          registry_file,
	          _SYSTEM_STRING( "evtx_test_tools_registry_file_variant.hive" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = registry_file_close(
	          registry_file,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = registry_file_free(
	          &registry_file,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	remove(
	 "evtx_test_tools_registry_file.hive" );

	remove(
	 "evtx_test_tools_registry_file_variant.hive" );

	return( 1 );

on_error:
	if( file_stream != NULL )
	{
		fclose(
		 file_stream );
	}
	if( file_data != NULL )
	{
		memory_free(
		 file_data );
	}
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( registry_file != NULL )
	{
		registry_file_free(
		 &registry_file,
		 NULL );
	}
	remove(
	 "evtx_test_tools_registry_file.hive" );

	remove(
	 "evtx_test_tools_registry_file_variant.hive" );

	return( 0 );
}

/* Tests the registry_file_close function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_registry_file_close(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = registry_file_close(
	          NULL,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the registry_file_signal_abort function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_registry_file_signal_abort(
     void )
{
	libcerror_error_t *error       = NULL;
	registry_file_t *registry_file = NULL;
	int result                     = 0;

	/* Test error cases
	 */
	result = registry_file_signal_abort(
	          NULL,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test signaling abort on a not open registry file
	 */
	result = registry_file_initialize(
	          &registry_file,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "registry_file",
	 registry_file );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = registry_file_signal_abort(
	          registry_file,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = registry_file_free(
	          &registry_file,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( registry_file != NULL )
	{
		registry_file_free(
		 &registry_file,
		 NULL );
	}
	return( 0 );
}

/* Tests the registry_file_set_ascii_codepage function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_registry_file_set_ascii_codepage(
     void )
{
	libcerror_error_t *error       = NULL;
	registry_file_t *registry_file = NULL;
	int result                     = 0;

	/* Test error cases
	 */
	result = registry_file_set_ascii_codepage(
	          NULL,
	          1252,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = registry_file_initialize(
	          &registry_file,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "registry_file",
	 registry_file );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = registry_file_set_ascii_codepage(
	          registry_file,
	          99999,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = registry_file_set_ascii_codepage(
	          registry_file,
	          1252,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = registry_file_free(
	          &registry_file,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( registry_file != NULL )
	{
		registry_file_free(
		 &registry_file,
		 NULL );
	}
	return( 0 );
}

/* Tests the registry_file_get_key_by_path function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_registry_file_get_key_by_path(
     void )
{
	libcerror_error_t *error           = NULL;
	libregf_key_t *key                 = NULL;
	registry_file_t *registry_file     = NULL;
	uint8_t *file_data                 = NULL;
	size_t file_data_size              = 0;
	FILE *file_stream                  = NULL;
	size_t fwrite_count                 = 0;
	size_t key_path_length             = 0;
	int fclose_result                  = 0;
	int result                         = 0;

	/* Test error cases
	 */
	result = registry_file_get_key_by_path(
	          NULL,
	          _SYSTEM_STRING( "ControlSet001" ),
	          13,
	          NULL,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = registry_file_initialize(
	          &registry_file,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "registry_file",
	 registry_file );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = registry_file_get_key_by_path(
	          registry_file,
	          _SYSTEM_STRING( "ControlSet001" ),
	          13,
	          &key,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test retrieving keys by path from a synthetic registry file
	 */
	file_data = evtx_test_data_generate_registry_file(
	             &file_data_size,
	             &error );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "file_data",
	 file_data );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	file_stream = fopen(
	               "evtx_test_tools_registry_file.hive",
	               "wb" );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	fwrite_count = fwrite(
	                file_data,
	                1,
	                file_data_size,
	                file_stream );

	EVTX_TEST_ASSERT_EQUAL_SIZE(
	 "fwrite_count",
	 fwrite_count,
	 file_data_size );

	fclose_result = fclose(
	                 file_stream );

	file_stream = NULL;

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "fclose_result",
	 fclose_result,
	 0 );

	memory_free(
	 file_data );

	file_data = NULL;

	result = registry_file_open(
	          registry_file,
	          _SYSTEM_STRING( "evtx_test_tools_registry_file.hive" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	key_path_length = system_string_length(
	                   _SYSTEM_STRING( "ControlSet001" ) );

	result = registry_file_get_key_by_path(
	          registry_file,
	          _SYSTEM_STRING( "ControlSet001" ),
	          key_path_length,
	          &key,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "key",
	 key );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libregf_key_free(
	          &key,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	key_path_length = system_string_length(
	                   _SYSTEM_STRING( "Microsoft\\Windows NT\\CurrentVersion" ) );

	result = registry_file_get_key_by_path(
	          registry_file,
	          _SYSTEM_STRING( "Microsoft\\Windows NT\\CurrentVersion" ),
	          key_path_length,
	          &key,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "key",
	 key );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libregf_key_free(
	          &key,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	key_path_length = system_string_length(
	                   _SYSTEM_STRING( "NonExistentKeyPath" ) );

	result = registry_file_get_key_by_path(
	          registry_file,
	          _SYSTEM_STRING( "NonExistentKeyPath" ),
	          key_path_length,
	          &key,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "key",
	 key );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = registry_file_close(
	          registry_file,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = registry_file_free(
	          &registry_file,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	remove(
	 "evtx_test_tools_registry_file.hive" );

	return( 1 );

on_error:
	if( file_stream != NULL )
	{
		fclose(
		 file_stream );
	}
	if( file_data != NULL )
	{
		memory_free(
		 file_data );
	}
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( key != NULL )
	{
		libregf_key_free(
		 &key,
		 NULL );
	}
	if( registry_file != NULL )
	{
		registry_file_free(
		 &registry_file,
		 NULL );
	}
	remove(
	 "evtx_test_tools_registry_file.hive" );

	return( 0 );
}

/* Writes generated data to a file
 * Returns 1 if successful or 0 if not
 */
static int evtx_test_tools_registry_file_write_file(
            const char *filename,
            const uint8_t *data,
            size_t data_size )
{
	FILE *file_stream  = NULL;
	size_t write_count = 0;

	file_stream = file_stream_open(
	               filename,
	               FILE_STREAM_BINARY_OPEN_WRITE );

	if( file_stream == NULL )
	{
		return( 0 );
	}
	write_count = file_stream_write(
	               file_stream,
	               data,
	               data_size );

	if( file_stream_close(
	     file_stream ) != 0 )
	{
		return( 0 );
	}
	return( ( write_count == data_size ) ? 1 : 0 );
}

/* Reads a key from the synthetic registry file
 * Returns 1 if successful, 0 if the key is not available or -1 on error
 */
static int evtx_test_tools_registry_file_read_keys(
            libcerror_error_t **error )
{
	libregf_key_t *key             = NULL;
	registry_file_t *registry_file = NULL;
	int is_available               = 1;
	int result                     = 0;

	result = registry_file_initialize(
	          &registry_file,
	          error );

	if( result != 1 )
	{
		goto on_error;
	}
	result = registry_file_set_ascii_codepage(
	          registry_file,
	          LIBREGF_CODEPAGE_WINDOWS_1252,
	          error );

	if( result != 1 )
	{
		goto on_error;
	}
	result = registry_file_open(
	          registry_file,
	          _SYSTEM_STRING( "evtx_test_scenario.hive" ),
	          error );

	if( result != 1 )
	{
		goto on_error;
	}
	result = registry_file_get_key_by_path(
	          registry_file,
	          _SYSTEM_STRING( "ControlSet001\\Services\\Eventlog" ),
	          system_string_length(
	           _SYSTEM_STRING( "ControlSet001\\Services\\Eventlog" ) ),
	          &key,
	          error );

	if( result == -1 )
	{
		goto on_error;
	}
	else if( result == 0 )
	{
		is_available = 0;
	}
	if( key != NULL )
	{
		result = libregf_key_free(
		          &key,
		          error );

		if( result != 1 )
		{
			goto on_error;
		}
	}
	result = registry_file_signal_abort(
	          registry_file,
	          error );

	if( result != 1 )
	{
		goto on_error;
	}
	result = registry_file_close(
	          registry_file,
	          error );

	if( result != 0 )
	{
		goto on_error;
	}
	result = registry_file_free(
	          &registry_file,
	          error );

	if( result != 1 )
	{
		goto on_error;
	}
	return( is_available );

on_error:
	if( key != NULL )
	{
		libregf_key_free(
		 &key,
		 NULL );
	}
	if( registry_file != NULL )
	{
		registry_file_free(
		 &registry_file,
		 NULL );
	}
	return( -1 );
}

/* Tests reading a key with failing memory functions
 * Returns 1 if successful or 0 if not
 */
static int evtx_test_tools_registry_file_read_keys_with_failures(
            void )
{
	libcerror_error_t *error   = NULL;
	int result                 = 0;

#if defined( HAVE_EVTX_TEST_MEMORY )
	int *attempts_before_fail  = NULL;
	int function_index         = 0;
	int test_number            = 0;
	int triggered              = 0;
#endif

	result = evtx_test_tools_registry_file_read_keys(
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( HAVE_EVTX_TEST_MEMORY )
	for( function_index = 0;
	     function_index < 3;
	     function_index++ )
	{
		attempts_before_fail = ( function_index == 0 ) ? &evtx_test_malloc_attempts_before_fail :
		                       ( function_index == 1 ) ? &evtx_test_realloc_attempts_before_fail :
		                                                 &evtx_test_memcpy_attempts_before_fail;
		test_number          = 0;

		do
		{
			*attempts_before_fail = test_number++;

			result = evtx_test_tools_registry_file_read_keys(
			          &error );

			triggered             = ( *attempts_before_fail == -1 );
			*attempts_before_fail = -1;

			/* Some allocation failures are tolerated
			 */
			if( result != 1 )
			{
				EVTX_TEST_ASSERT_EQUAL_INT(
				 "triggered",
				 triggered,
				 1 );
			}
			if( result == -1 )
			{
				EVTX_TEST_ASSERT_IS_NOT_NULL(
				 "error",
				 error );
			}
			if( error != NULL )
			{
				libcerror_error_free(
				 &error );
			}
		}
		while( triggered != 0 );
	}
#endif /* defined( HAVE_EVTX_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests reading registry keys, also with failing memory functions
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_registry_file_read_keys_memory_failures(
     void )
{
	libcerror_error_t *error = NULL;
	uint8_t *file_data       = NULL;
	size_t file_data_size    = 0;
	int result               = 0;

	file_data = evtx_test_data_generate_registry_file(
	             &file_data_size,
	             &error );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "file_data",
	 file_data );

	result = evtx_test_tools_registry_file_write_file(
	          "evtx_test_scenario.hive",
	          file_data,
	          file_data_size );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = evtx_test_tools_registry_file_read_keys_with_failures();

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	remove(
	 "evtx_test_scenario.hive" );

	memory_free(
	 file_data );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	remove(
	 "evtx_test_scenario.hive" );

	if( file_data != NULL )
	{
		memory_free(
		 file_data );
	}
	return( 0 );
}

/* Appends a named key (nk) cell to hive bin data
 * Returns the offset of the cell
 */
static size_t evtx_test_tools_registry_file_append_key(
               uint8_t *bin_data,
               size_t *bin_offset,
               const char *name,
               uint32_t number_of_sub_keys,
               uint32_t sub_key_list_offset,
               uint32_t number_of_values,
               uint32_t values_list_offset )
{
	uint8_t *key_data  = NULL;
	size_t cell_offset = *bin_offset;
	size_t cell_size   = 0;
	size_t name_length = 0;

	name_length = narrow_string_length(
	               name );

	cell_size = ( ( 4 + 76 + name_length + 7 ) / 8 ) * 8;

	byte_stream_copy_from_uint32_little_endian(
	 &( bin_data[ cell_offset ] ),
	 (uint32_t) ( 0 - (int32_t) cell_size ) );

	key_data = &( bin_data[ cell_offset + 4 ] );

	key_data[ 0 ] = 'n';
	key_data[ 1 ] = 'k';
	key_data[ 2 ] = 0x20;

	byte_stream_copy_from_uint32_little_endian(
	 &( key_data[ 0x14 ] ),
	 number_of_sub_keys );

	byte_stream_copy_from_uint32_little_endian(
	 &( key_data[ 0x1c ] ),
	 sub_key_list_offset );

	byte_stream_copy_from_uint32_little_endian(
	 &( key_data[ 0x24 ] ),
	 number_of_values );

	byte_stream_copy_from_uint32_little_endian(
	 &( key_data[ 0x28 ] ),
	 values_list_offset );

	byte_stream_copy_from_uint32_little_endian(
	 &( key_data[ 0x2c ] ),
	 (uint32_t) 0xffffffffUL );

	byte_stream_copy_from_uint32_little_endian(
	 &( key_data[ 0x30 ] ),
	 (uint32_t) 0xffffffffUL );

	byte_stream_copy_from_uint16_little_endian(
	 &( key_data[ 0x48 ] ),
	 (uint16_t) name_length );

	memory_copy(
	 &( key_data[ 0x4c ] ),
	 name,
	 name_length );

	*bin_offset += cell_size;

	return( cell_offset );
}

/* Writes a registry file with a root key and its sub keys
 * If current_control_set is not 0 a Select key with a Current value is added
 * Returns 1 if successful or 0 if not
 */
static int evtx_test_tools_registry_file_write_hive(
            const char *filename,
            const char *root_key_name,
            int number_of_sub_keys,
            const char * const sub_key_names[],
            uint32_t current_control_set )
{
	uint8_t file_data[ 8192 ];

	uint8_t *bin_data      = &( file_data[ 4096 ] );
	size_t bin_offset      = 32;
	size_t checksum_offset = 0;
	size_t list_offset     = 0;
	size_t root_key_offset = 0;
	size_t sub_key_offset  = 0;
	size_t value_offset    = 0;
	size_t values_offset   = 0;
	uint32_t checksum      = 0;
	uint32_t value_32bit   = 0;
	int number_of_keys     = 0;
	int sub_key_index      = 0;

	memory_set(
	 file_data,
	 0,
	 8192 );

	number_of_keys = number_of_sub_keys + ( ( current_control_set != 0 ) ? 1 : 0 );

	/* The sub key list
	 */
	list_offset = bin_offset;

	byte_stream_copy_from_uint32_little_endian(
	 &( bin_data[ list_offset ] ),
	 (uint32_t) ( 0 - (int32_t) 48 ) );

	bin_data[ list_offset + 4 ] = 'l';
	bin_data[ list_offset + 5 ] = 'f';
	bin_data[ list_offset + 6 ] = (uint8_t) number_of_keys;

	bin_offset += 48;

	root_key_offset = evtx_test_tools_registry_file_append_key(
	                   bin_data,
	                   &bin_offset,
	                   root_key_name,
	                   (uint32_t) number_of_keys,
	                   (uint32_t) list_offset,
	                   0,
	                   (uint32_t) 0xffffffffUL );

	for( sub_key_index = 0;
	     sub_key_index < number_of_sub_keys;
	     sub_key_index++ )
	{
		sub_key_offset = evtx_test_tools_registry_file_append_key(
		                  bin_data,
		                  &bin_offset,
		                  sub_key_names[ sub_key_index ],
		                  0,
		                  (uint32_t) 0xffffffffUL,
		                  0,
		                  (uint32_t) 0xffffffffUL );

		byte_stream_copy_from_uint32_little_endian(
		 &( bin_data[ list_offset + 8 + ( sub_key_index * 8 ) ] ),
		 (uint32_t) sub_key_offset );
	}
	if( current_control_set != 0 )
	{
		/* The value key (vk) of Current with inline data
		 */
		value_offset = bin_offset;

		byte_stream_copy_from_uint32_little_endian(
		 &( bin_data[ value_offset ] ),
		 (uint32_t) ( 0 - (int32_t) 32 ) );

		bin_data[ value_offset + 4 ] = 'v';
		bin_data[ value_offset + 5 ] = 'k';
		bin_data[ value_offset + 6 ] = 7;

		byte_stream_copy_from_uint32_little_endian(
		 &( bin_data[ value_offset + 8 ] ),
		 (uint32_t) 0x80000004UL );

		byte_stream_copy_from_uint32_little_endian(
		 &( bin_data[ value_offset + 12 ] ),
		 current_control_set );

		byte_stream_copy_from_uint32_little_endian(
		 &( bin_data[ value_offset + 16 ] ),
		 (uint32_t) 4 );

		byte_stream_copy_from_uint16_little_endian(
		 &( bin_data[ value_offset + 20 ] ),
		 (uint16_t) 1 );

		memory_copy(
		 &( bin_data[ value_offset + 24 ] ),
		 "Current",
		 7 );

		bin_offset += 32;

		values_offset = bin_offset;

		byte_stream_copy_from_uint32_little_endian(
		 &( bin_data[ values_offset ] ),
		 (uint32_t) ( 0 - (int32_t) 8 ) );

		byte_stream_copy_from_uint32_little_endian(
		 &( bin_data[ values_offset + 4 ] ),
		 (uint32_t) value_offset );

		bin_offset += 8;

		sub_key_offset = evtx_test_tools_registry_file_append_key(
		                  bin_data,
		                  &bin_offset,
		                  "Select",
		                  0,
		                  (uint32_t) 0xffffffffUL,
		                  1,
		                  (uint32_t) values_offset );

		byte_stream_copy_from_uint32_little_endian(
		 &( bin_data[ list_offset + 8 + ( number_of_sub_keys * 8 ) ] ),
		 (uint32_t) sub_key_offset );
	}
	/* The remainder of the hive bin is a free cell
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( bin_data[ bin_offset ] ),
	 (uint32_t) ( 4096 - bin_offset ) );

	/* The base block and hive bin header
	 */
	memory_copy(
	 file_data,
	 "regf",
	 4 );

	byte_stream_copy_from_uint32_little_endian(
	 &( file_data[ 4 ] ),
	 (uint32_t) 1 );

	byte_stream_copy_from_uint32_little_endian(
	 &( file_data[ 8 ] ),
	 (uint32_t) 1 );

	byte_stream_copy_from_uint32_little_endian(
	 &( file_data[ 0x14 ] ),
	 (uint32_t) 1 );

	byte_stream_copy_from_uint32_little_endian(
	 &( file_data[ 0x18 ] ),
	 (uint32_t) 3 );

	byte_stream_copy_from_uint32_little_endian(
	 &( file_data[ 0x20 ] ),
	 (uint32_t) 1 );

	byte_stream_copy_from_uint32_little_endian(
	 &( file_data[ 0x24 ] ),
	 (uint32_t) root_key_offset );

	byte_stream_copy_from_uint32_little_endian(
	 &( file_data[ 0x28 ] ),
	 (uint32_t) 4096 );

	for( checksum_offset = 0;
	     checksum_offset < 508;
	     checksum_offset += 4 )
	{
		byte_stream_copy_to_uint32_little_endian(
		 &( file_data[ checksum_offset ] ),
		 value_32bit );

		checksum ^= value_32bit;
	}
	byte_stream_copy_from_uint32_little_endian(
	 &( file_data[ 508 ] ),
	 checksum );

	memory_copy(
	 bin_data,
	 "hbin",
	 4 );

	byte_stream_copy_from_uint32_little_endian(
	 &( bin_data[ 8 ] ),
	 (uint32_t) 4096 );

	return( evtx_test_tools_registry_file_write_file(
	         filename,
	         file_data,
	         8192 ) );
}

/* Tests opening registry files with different root keys and control sets
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_registry_file_open_variants(
     void )
{
	const char *sub_key_names[ 2 ]     = { "ControlSet001", "ControlSet002" };
	const char *root_key_names[ 5 ]    = {
		"CMI-CreateHive{01234567-0123-0123-0123-0123456789AB}",
		"CsiTool-CreateHive-{01234567-0123-0123-0123-0123456789AB}",
		"CMI-CreateHive{01234567-0123-0123-0123-0123456789AB)",
		"CsiTool-CreateHive-{01234567-0123-0123-0123-0123456789AB)",
		"UnknownRoot1" };
	uint32_t current_control_sets[ 3 ] = { 1, 2, 7 };

	libcerror_error_t *error           = NULL;
	registry_file_t *registry_file     = NULL;
	int expected_control_set           = 0;
	int expected_is_root_key           = 0;
	int is_root_key                    = 0;
	int result                         = 0;
	int variant                        = 0;

	/* Variants 0 to 4 have a root key with a single sub key,
	 * variants 5 to 7 have control set sub keys and a Select key
	 */
	for( variant = 0;
	     variant < 8;
	     variant++ )
	{
		if( variant < 5 )
		{
			result = evtx_test_tools_registry_file_write_hive(
			          "evtx_test_variant.hive",
			          root_key_names[ variant ],
			          1,
			          sub_key_names,
			          0 );
		}
		else
		{
			result = evtx_test_tools_registry_file_write_hive(
			          "evtx_test_variant.hive",
			          "ROOT",
			          2,
			          sub_key_names,
			          current_control_sets[ variant - 5 ] );
		}
		EVTX_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = registry_file_initialize(
		          &registry_file,
		          &error );

		EVTX_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = registry_file_open(
		          registry_file,
		          _SYSTEM_STRING( "evtx_test_variant.hive" ),
		          &error );

		if( ( variant >= 2 )
		 && ( variant < 5 ) )
		{
			/* The base key of an unknown single sub key root cannot be determined
			 */
			EVTX_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			EVTX_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
		else
		{
			EVTX_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			EVTX_TEST_ASSERT_IS_NULL(
			 "error",
			 error );

			is_root_key          = ( registry_file->base_key == registry_file->root_key );
			expected_is_root_key = ( variant >= 5 );

			EVTX_TEST_ASSERT_EQUAL_INT(
			 "is_root_key",
			 is_root_key,
			 expected_is_root_key );
		}
		if( variant >= 5 )
		{
			expected_control_set = ( variant == 6 ) ? 2 : 1;

			EVTX_TEST_ASSERT_EQUAL_INT(
			 "current_control_set",
			 (int) registry_file->current_control_set,
			 expected_control_set );

			if( expected_control_set == 2 )
			{
				EVTX_TEST_ASSERT_EQUAL_INTPTR(
				 "current_control_set_key",
				 (intptr_t) registry_file->current_control_set_key,
				 (intptr_t) registry_file->control_set2_key );
			}
			else
			{
				EVTX_TEST_ASSERT_EQUAL_INTPTR(
				 "current_control_set_key",
				 (intptr_t) registry_file->current_control_set_key,
				 (intptr_t) registry_file->control_set1_key );
			}
		}
		result = registry_file_free(
		          &registry_file,
		          &error );

		EVTX_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	remove(
	 "evtx_test_variant.hive" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( registry_file != NULL )
	{
		registry_file_free(
		 &registry_file,
		 NULL );
	}
	remove(
	 "evtx_test_variant.hive" );

	return( 0 );
}

/* Changes the value type of the Current value of a registry file
 * Returns 1 if successful or 0 if not
 */
static int evtx_test_tools_registry_file_set_current_value_type(
            const char *filename )
{
	uint8_t file_data[ 8192 ];

	FILE *file_stream  = NULL;
	size_t data_offset = 0;
	size_t read_count  = 0;

	file_stream = file_stream_open(
	               filename,
	               FILE_STREAM_BINARY_OPEN_READ );

	if( file_stream == NULL )
	{
		return( 0 );
	}
	read_count = file_stream_read(
	              file_stream,
	              file_data,
	              8192 );

	file_stream_close(
	 file_stream );

	if( read_count != 8192 )
	{
		return( 0 );
	}
	for( data_offset = 4096;
	     data_offset < ( 8192 - 24 );
	     data_offset++ )
	{
		if( memory_compare(
		     &( file_data[ data_offset ] ),
		     "Current",
		     7 ) == 0 )
		{
			/* The value type is stored 8 bytes before the name
			 */
			file_data[ data_offset - 8 ] = 1;

			return( evtx_test_tools_registry_file_write_file(
			         filename,
			         file_data,
			         8192 ) );
		}
	}
	return( 0 );
}

/* Tests the registry file functions with a REGF file that was closed
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_registry_file_damaged_regf_file(
     void )
{
	const char *sub_key_names[ 2 ] = { "ControlSet001", "ControlSet002" };

	libcerror_error_t *error       = NULL;
	registry_file_t *registry_file = NULL;
	int result                     = 0;

	result = evtx_test_tools_registry_file_write_hive(
	          "evtx_test_damaged.hive",
	          "ROOT",
	          2,
	          sub_key_names,
	          1 );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = registry_file_initialize(
	          &registry_file,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test a Current value that is not a 32-bit integer, its value type is changed into a string
	 */
	result = evtx_test_tools_registry_file_set_current_value_type(
	          "evtx_test_damaged.hive" );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = registry_file_open(
	          registry_file,
	          _SYSTEM_STRING( "evtx_test_damaged.hive" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = evtx_test_tools_registry_file_write_hive(
	          "evtx_test_damaged.hive",
	          "ROOT",
	          2,
	          sub_key_names,
	          1 );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test free where closing the REGF file fails since it was already closed
	 */
	result = registry_file_open(
	          registry_file,
	          _SYSTEM_STRING( "evtx_test_damaged.hive" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_file_close(
	          registry_file->regf_file,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = registry_file_free(
	          &registry_file,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "registry_file",
	 registry_file );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	remove(
	 "evtx_test_damaged.hive" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( registry_file != NULL )
	{
		registry_file_free(
		 &registry_file,
		 NULL );
	}
	remove(
	 "evtx_test_damaged.hive" );

	return( 0 );
}

#if defined( HAVE_EVTX_TEST_MEMORY )

/* Tests opening a registry file with control sets with failing memory functions
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_registry_file_open_control_sets_memory_failures(
     void )
{
	const char *sub_key_names[ 2 ] = { "ControlSet001", "ControlSet002" };

	libcerror_error_t *error       = NULL;
	registry_file_t *registry_file = NULL;
	int result                     = 0;
	int variant                    = 0;
	int test_number                = 0;
	int triggered                  = 0;

	/* Variant 0 has control sets and variant 1 a root key with a single sub key
	 */
	for( variant = 0;
	     variant < 2;
	     variant++ )
	{
		test_number = 0;

		result = evtx_test_tools_registry_file_write_hive(
		          "evtx_test_memory.hive",
		          ( variant == 0 ) ? "ROOT" : "CMI-CreateHive{01234567-0123-0123-0123-0123456789AB}",
		          ( variant == 0 ) ? 2 : 1,
		          sub_key_names,
		          ( variant == 0 ) ? 2 : 0 );

		EVTX_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		do
		{
			result = registry_file_initialize(
			          &registry_file,
			          &error );

			EVTX_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			evtx_test_malloc_attempts_before_fail = test_number++;

			result = registry_file_open(
			          registry_file,
			          _SYSTEM_STRING( "evtx_test_memory.hive" ),
			          &error );

			triggered                             = ( evtx_test_malloc_attempts_before_fail == -1 );
			evtx_test_malloc_attempts_before_fail = -1;

			if( result != 1 )
			{
				EVTX_TEST_ASSERT_EQUAL_INT(
				 "triggered",
				 triggered,
				 1 );

				EVTX_TEST_ASSERT_IS_NOT_NULL(
				 "error",
				 error );
			}
			if( error != NULL )
			{
				libcerror_error_free(
				 &error );
			}
			result = registry_file_free(
			          &registry_file,
			          &error );

			EVTX_TEST_ASSERT_IS_NULL(
			 "registry_file",
			 registry_file );

			if( error != NULL )
			{
				libcerror_error_free(
				 &error );
			}
		}
		while( triggered != 0 );
	}
	remove(
	 "evtx_test_memory.hive" );

	return( 1 );

on_error:
	evtx_test_malloc_attempts_before_fail = -1;

	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( registry_file != NULL )
	{
		registry_file_free(
		 &registry_file,
		 NULL );
	}
	remove(
	 "evtx_test_memory.hive" );

	return( 0 );
}

#endif /* defined( HAVE_EVTX_TEST_MEMORY ) */

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc EVTX_TEST_ATTRIBUTE_UNUSED,
     wchar_t * const argv[] EVTX_TEST_ATTRIBUTE_UNUSED )
#else
int main(
     int argc EVTX_TEST_ATTRIBUTE_UNUSED,
     char * const argv[] EVTX_TEST_ATTRIBUTE_UNUSED )
#endif
{
	EVTX_TEST_UNREFERENCED_PARAMETER( argc )
	EVTX_TEST_UNREFERENCED_PARAMETER( argv )

	EVTX_TEST_RUN(
	 "registry_file_initialize",
	 evtx_test_tools_registry_file_initialize );

	EVTX_TEST_RUN(
	 "registry_file_free",
	 evtx_test_tools_registry_file_free );

	EVTX_TEST_RUN(
	 "registry_file_open",
	 evtx_test_tools_registry_file_open );

	EVTX_TEST_RUN(
	 "registry_file_close",
	 evtx_test_tools_registry_file_close );

	EVTX_TEST_RUN(
	 "registry_file_signal_abort",
	 evtx_test_tools_registry_file_signal_abort );

	EVTX_TEST_RUN(
	 "registry_file_set_ascii_codepage",
	 evtx_test_tools_registry_file_set_ascii_codepage );

	EVTX_TEST_RUN(
	 "registry_file_get_key_by_path",
	 evtx_test_tools_registry_file_get_key_by_path );

	EVTX_TEST_RUN(
	 "registry_file_read_keys_memory_failures",
	 evtx_test_tools_registry_file_read_keys_memory_failures );

	EVTX_TEST_RUN(
	 "registry_file_open_variants",
	 evtx_test_tools_registry_file_open_variants );

	EVTX_TEST_RUN(
	 "registry_file_damaged_regf_file",
	 evtx_test_tools_registry_file_damaged_regf_file );

#if defined( HAVE_EVTX_TEST_MEMORY )

	EVTX_TEST_RUN(
	 "registry_file_open_control_sets_memory_failures",
	 evtx_test_tools_registry_file_open_control_sets_memory_failures );

#endif /* defined( HAVE_EVTX_TEST_MEMORY ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}

