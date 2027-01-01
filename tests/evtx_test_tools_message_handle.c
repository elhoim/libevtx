/*
 * Tools message_handle type test program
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

#include "../evtxtools/evtxtools_libcpath.h"
#include "../evtxtools/message_handle.h"

/* Tests the message_handle_initialize function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_message_handle_initialize(
     void )
{
	libcerror_error_t *error         = NULL;
	message_handle_t *message_handle = NULL;
	int result                       = 0;

#if defined( HAVE_EVTX_TEST_MEMORY )
	int number_of_malloc_fail_tests  = 1;
	int number_of_memset_fail_tests  = 1;
	int test_number                  = 0;
#endif

	/* Test regular cases
	 */
	result = message_handle_initialize(
	          &message_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "message_handle",
	 message_handle );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_free(
	          &message_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "message_handle",
	 message_handle );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = message_handle_initialize(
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

	message_handle = (message_handle_t *) 0x12345678UL;

	result = message_handle_initialize(
	          &message_handle,
	          &error );

	message_handle = NULL;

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
		/* Test message_handle_initialize with malloc failing
		 */
		evtx_test_malloc_attempts_before_fail = test_number;

		result = message_handle_initialize(
		          &message_handle,
		          &error );

		if( evtx_test_malloc_attempts_before_fail != -1 )
		{
			evtx_test_malloc_attempts_before_fail = -1;

			if( message_handle != NULL )
			{
				message_handle_free(
				 &message_handle,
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
			 "message_handle",
			 message_handle );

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
		/* Test message_handle_initialize with memset failing
		 */
		evtx_test_memset_attempts_before_fail = test_number;

		result = message_handle_initialize(
		          &message_handle,
		          &error );

		if( evtx_test_memset_attempts_before_fail != -1 )
		{
			evtx_test_memset_attempts_before_fail = -1;

			if( message_handle != NULL )
			{
				message_handle_free(
				 &message_handle,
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
			 "message_handle",
			 message_handle );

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
	if( message_handle != NULL )
	{
		message_handle_free(
		 &message_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the message_handle_free function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_message_handle_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = message_handle_free(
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

/* Writes a synthetic registry file to disk
 * Returns 1 if successful or 0 if not
 */
static int evtx_test_tools_message_handle_write_registry_file(
            const char *filename )
{
	libcerror_error_t *error = NULL;
	uint8_t *file_data        = NULL;
	size_t file_data_size     = 0;
	FILE *file_stream         = NULL;
	size_t fwrite_count        = 0;
	int fclose_result         = 0;
	int result               = 0;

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
	               filename,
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

	result = 1;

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
	return( result );
}

/* Tests the message_handle_set_ascii_codepage function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_message_handle_set_ascii_codepage(
     void )
{
	libcerror_error_t *error         = NULL;
	message_handle_t *message_handle = NULL;
	int result                       = 0;

	/* Test error cases
	 */
	result = message_handle_set_ascii_codepage(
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

	result = message_handle_initialize(
	          &message_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "message_handle",
	 message_handle );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_set_ascii_codepage(
	          message_handle,
	          1252,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_free(
	          &message_handle,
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
	if( message_handle != NULL )
	{
		message_handle_free(
		 &message_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the message_handle_set_preferred_language_identifier function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_message_handle_set_preferred_language_identifier(
     void )
{
	libcerror_error_t *error         = NULL;
	message_handle_t *message_handle = NULL;
	int result                       = 0;

	/* Test error cases
	 */
	result = message_handle_set_preferred_language_identifier(
	          NULL,
	          0x00000409UL,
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

	result = message_handle_initialize(
	          &message_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "message_handle",
	 message_handle );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_set_preferred_language_identifier(
	          message_handle,
	          0x00000409UL,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_free(
	          &message_handle,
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
	if( message_handle != NULL )
	{
		message_handle_free(
		 &message_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the message_handle_set_software_registry_filename function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_message_handle_set_software_registry_filename(
     void )
{
	libcerror_error_t *error         = NULL;
	message_handle_t *message_handle = NULL;
	int result                       = 0;

	/* Test error cases
	 */
	result = message_handle_set_software_registry_filename(
	          NULL,
	          _SYSTEM_STRING( "evtx_test_tools_message_handle.hive" ),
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

	result = message_handle_initialize(
	          &message_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "message_handle",
	 message_handle );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_set_software_registry_filename(
	          message_handle,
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

	result = message_handle_free(
	          &message_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_initialize(
	          &message_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "message_handle",
	 message_handle );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_set_software_registry_filename(
	          message_handle,
	          _SYSTEM_STRING( "evtx_test_tools_message_handle.hive" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_free(
	          &message_handle,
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
	if( message_handle != NULL )
	{
		message_handle_free(
		 &message_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the message_handle_set_system_registry_filename function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_message_handle_set_system_registry_filename(
     void )
{
	libcerror_error_t *error         = NULL;
	message_handle_t *message_handle = NULL;
	int result                       = 0;

	/* Test error cases
	 */
	result = message_handle_set_system_registry_filename(
	          NULL,
	          _SYSTEM_STRING( "evtx_test_tools_message_handle.hive" ),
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

	result = message_handle_initialize(
	          &message_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "message_handle",
	 message_handle );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_set_system_registry_filename(
	          message_handle,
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

	result = message_handle_free(
	          &message_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_initialize(
	          &message_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "message_handle",
	 message_handle );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_set_system_registry_filename(
	          message_handle,
	          _SYSTEM_STRING( "evtx_test_tools_message_handle.hive" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_free(
	          &message_handle,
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
	if( message_handle != NULL )
	{
		message_handle_free(
		 &message_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the message_handle_set_registry_directory_name function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_message_handle_set_registry_directory_name(
     void )
{
	libcerror_error_t *error         = NULL;
	message_handle_t *message_handle = NULL;
	int result                       = 0;

	/* Test error cases
	 */
	result = message_handle_set_registry_directory_name(
	          NULL,
	          _SYSTEM_STRING( "config" ),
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

	result = message_handle_initialize(
	          &message_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "message_handle",
	 message_handle );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_set_registry_directory_name(
	          message_handle,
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

	result = message_handle_set_registry_directory_name(
	          message_handle,
	          _SYSTEM_STRING( "config" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_free(
	          &message_handle,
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
	if( message_handle != NULL )
	{
		message_handle_free(
		 &message_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the message_handle_set_resource_files_path function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_message_handle_set_resource_files_path(
     void )
{
	libcerror_error_t *error         = NULL;
	message_handle_t *message_handle = NULL;
	int result                       = 0;

	/* Test error cases
	 */
	result = message_handle_set_resource_files_path(
	          NULL,
	          _SYSTEM_STRING( "resource_files" ),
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

	result = message_handle_initialize(
	          &message_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "message_handle",
	 message_handle );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_set_resource_files_path(
	          message_handle,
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

	result = message_handle_set_resource_files_path(
	          message_handle,
	          _SYSTEM_STRING( "resource_files" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_free(
	          &message_handle,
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
	if( message_handle != NULL )
	{
		message_handle_free(
		 &message_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the message_handle_signal_abort function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_message_handle_signal_abort(
     void )
{
	libcerror_error_t *error         = NULL;
	message_handle_t *message_handle = NULL;
	int result                       = 0;

	/* Test error cases
	 */
	result = message_handle_signal_abort(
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

	result = message_handle_initialize(
	          &message_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "message_handle",
	 message_handle );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_signal_abort(
	          message_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_free(
	          &message_handle,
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
	if( message_handle != NULL )
	{
		message_handle_free(
		 &message_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the message_handle_close_input function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_message_handle_close_input(
     void )
{
	libcerror_error_t *error         = NULL;
	message_handle_t *message_handle = NULL;
	int result                       = 0;

	/* Test error cases
	 */
	result = message_handle_close_input(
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

	result = message_handle_initialize(
	          &message_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "message_handle",
	 message_handle );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_close_input(
	          message_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_free(
	          &message_handle,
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
	if( message_handle != NULL )
	{
		message_handle_free(
		 &message_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the message_handle_open_software_registry_file function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_message_handle_open_software_registry_file(
     void )
{
	libcerror_error_t *error         = NULL;
	message_handle_t *message_handle = NULL;
	int result                       = 0;

	/* Test error cases
	 */
	result = message_handle_open_software_registry_file(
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

	result = evtx_test_tools_message_handle_write_registry_file(
	          "evtx_test_tools_message_handle.hive" );

	if( result != 1 )
	{
		goto on_error;
	}
	result = message_handle_initialize(
	          &message_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "message_handle",
	 message_handle );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_set_software_registry_filename(
	          message_handle,
	          _SYSTEM_STRING( "non_existing_registry_file" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_open_software_registry_file(
	          message_handle,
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

	result = message_handle_free(
	          &message_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_initialize(
	          &message_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "message_handle",
	 message_handle );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_set_software_registry_filename(
	          message_handle,
	          _SYSTEM_STRING( "evtx_test_tools_message_handle.hive" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_open_software_registry_file(
	          message_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_close_input(
	          message_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_free(
	          &message_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	remove(
	 "evtx_test_tools_message_handle.hive" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( message_handle != NULL )
	{
		message_handle_free(
		 &message_handle,
		 NULL );
	}
	remove(
	 "evtx_test_tools_message_handle.hive" );

	return( 0 );
}

/* Tests the message_handle_open_system_registry_file function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_message_handle_open_system_registry_file(
     void )
{
	libcerror_error_t *error         = NULL;
	message_handle_t *message_handle = NULL;
	system_character_t *value_string = NULL;
	size_t value_string_size         = 0;
	int result                       = 0;

	/* Test error cases
	 */
	result = message_handle_open_system_registry_file(
	          NULL,
	          "System",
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

	result = evtx_test_tools_message_handle_write_registry_file(
	          "evtx_test_tools_message_handle.hive" );

	if( result != 1 )
	{
		goto on_error;
	}
	result = message_handle_initialize(
	          &message_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "message_handle",
	 message_handle );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_set_system_registry_filename(
	          message_handle,
	          _SYSTEM_STRING( "non_existing_registry_file" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_open_system_registry_file(
	          message_handle,
	          "System",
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

	result = message_handle_free(
	          &message_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_initialize(
	          &message_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "message_handle",
	 message_handle );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_set_software_registry_filename(
	          message_handle,
	          _SYSTEM_STRING( "evtx_test_tools_message_handle.hive" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_open_software_registry_file(
	          message_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_set_system_registry_filename(
	          message_handle,
	          _SYSTEM_STRING( "evtx_test_tools_message_handle.hive" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_open_system_registry_file(
	          message_handle,
	          "System",
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test retrieving a value by event source
	 */
	result = message_handle_get_value_by_event_source(
	          message_handle,
	          _SYSTEM_STRING( "TestEventSource1" ),
	          system_string_length(
	           _SYSTEM_STRING( "TestEventSource1" ) ),
	          _SYSTEM_STRING( "TestValue1" ),
	          system_string_length(
	           _SYSTEM_STRING( "TestValue1" ) ),
	          &value_string,
	          &value_string_size,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "value_string",
	 value_string );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( system_string_compare(
	     value_string,
	     _SYSTEM_STRING( "TestStringValue1" ),
	     system_string_length(
	      _SYSTEM_STRING( "TestStringValue1" ) ) ) != 0 )
	{
		EVTX_TEST_ASSERT_EQUAL_INT(
		 "value_string",
		 0,
		 1 );
	}
	memory_free(
	 value_string );

	value_string        = NULL;
	value_string_size   = 0;

	/* Test retrieving a value by event source from the second control set
	 */
	result = message_handle_get_value_by_event_source(
	          message_handle,
	          _SYSTEM_STRING( "TestEventSource2" ),
	          system_string_length(
	           _SYSTEM_STRING( "TestEventSource2" ) ),
	          _SYSTEM_STRING( "TestValue1" ),
	          system_string_length(
	           _SYSTEM_STRING( "TestValue1" ) ),
	          &value_string,
	          &value_string_size,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "value_string",
	 value_string );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( system_string_compare(
	     value_string,
	     _SYSTEM_STRING( "TestStringValue2" ),
	     system_string_length(
	      _SYSTEM_STRING( "TestStringValue2" ) ) ) != 0 )
	{
		EVTX_TEST_ASSERT_EQUAL_INT(
		 "value_string",
		 0,
		 1 );
	}
	memory_free(
	 value_string );

	value_string        = NULL;
	value_string_size   = 0;

	/* Test retrieving a value by provider identifier
	 */
	result = message_handle_get_value_by_provider_identifier(
	          message_handle,
	          _SYSTEM_STRING( "{11111111-1111-1111-1111-111111111111}" ),
	          system_string_length(
	           _SYSTEM_STRING( "{11111111-1111-1111-1111-111111111111}" ) ),
	          _SYSTEM_STRING( "TestValue" ),
	          system_string_length(
	           _SYSTEM_STRING( "TestValue" ) ),
	          &value_string,
	          &value_string_size,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "value_string",
	 value_string );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( system_string_compare(
	     value_string,
	     _SYSTEM_STRING( "TestProviderValue" ),
	     system_string_length(
	      _SYSTEM_STRING( "TestProviderValue" ) ) ) != 0 )
	{
		EVTX_TEST_ASSERT_EQUAL_INT(
		 "value_string",
		 0,
		 1 );
	}
	memory_free(
	 value_string );

	value_string        = NULL;
	value_string_size   = 0;

	result = message_handle_close_input(
	          message_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_free(
	          &message_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	remove(
	 "evtx_test_tools_message_handle.hive" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( value_string != NULL )
	{
		memory_free(
		 value_string );
	}
	if( message_handle != NULL )
	{
		message_handle_free(
		 &message_handle,
		 NULL );
	}
	remove(
	 "evtx_test_tools_message_handle.hive" );

	return( 0 );
}

/* Tests the message_handle_open_input function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_message_handle_open_input(
     void )
{
	libcerror_error_t *error         = NULL;
	message_handle_t *message_handle = NULL;
	int result                       = 0;

	/* Test error cases
	 */
	result = message_handle_open_input(
	          NULL,
	          "System",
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

	result = evtx_test_tools_message_handle_write_registry_file(
	          "evtx_test_tools_message_handle.hive" );

	if( result != 1 )
	{
		goto on_error;
	}
	result = message_handle_initialize(
	          &message_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "message_handle",
	 message_handle );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_set_software_registry_filename(
	          message_handle,
	          _SYSTEM_STRING( "evtx_test_tools_message_handle.hive" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_set_system_registry_filename(
	          message_handle,
	          _SYSTEM_STRING( "evtx_test_tools_message_handle.hive" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_open_input(
	          message_handle,
	          "System",
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_close_input(
	          message_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_free(
	          &message_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	remove(
	 "evtx_test_tools_message_handle.hive" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( message_handle != NULL )
	{
		message_handle_free(
		 &message_handle,
		 NULL );
	}
	remove(
	 "evtx_test_tools_message_handle.hive" );

	return( 0 );
}

/* Tests the message_handle_get_resource_file function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_message_handle_get_resource_file(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = message_handle_get_resource_file(
	          NULL,
	          NULL,
	          0,
	          NULL,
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

/* Tests the message_handle_get_mui_resource_file function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_message_handle_get_mui_resource_file(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = message_handle_get_mui_resource_file(
	          NULL,
	          NULL,
	          0,
	          NULL,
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

/* Tests the message_handle_get_mui_resource_file_from_cache function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_message_handle_get_mui_resource_file_from_cache(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = message_handle_get_mui_resource_file_from_cache(
	          NULL,
	          NULL,
	          0,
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

/* Tests the message_handle_get_resource_file_by_provider_identifier function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_message_handle_get_resource_file_by_provider_identifier(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = message_handle_get_resource_file_by_provider_identifier(
	          NULL,
	          NULL,
	          0,
	          NULL,
	          0,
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

/* Tests the message_handle_get_message_string function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_message_handle_get_message_string(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = message_handle_get_message_string(
	          NULL,
	          NULL,
	          0,
	          0x00000000UL,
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

/* Tests the message_handle_get_message_string_from_resource_file function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_message_handle_get_message_string_from_resource_file(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = message_handle_get_message_string_from_resource_file(
	          NULL,
	          NULL,
	          0,
	          0x00000000UL,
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

/* Tests the message_handle_get_value_by_event_source function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_message_handle_get_value_by_event_source(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = message_handle_get_value_by_event_source(
	          NULL,
	          NULL,
	          0,
	          NULL,
	          0,
	          NULL,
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

/* Tests the message_handle_get_value_by_provider_identifier function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_message_handle_get_value_by_provider_identifier(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = message_handle_get_value_by_provider_identifier(
	          NULL,
	          NULL,
	          0,
	          NULL,
	          0,
	          NULL,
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

/* Tests the message_handle_get_resource_file_path function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_message_handle_get_resource_file_path(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = message_handle_get_resource_file_path(
	          NULL,
	          NULL,
	          0,
	          NULL,
	          0,
	          NULL,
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

/* Tests the message_handle_get_resource_file_from_cache function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_message_handle_get_resource_file_from_cache(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = message_handle_get_resource_file_from_cache(
	          NULL,
	          NULL,
	          0,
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

/* Tests the message_handle_open_input, message_handle_open_software_registry_file
 * and message_handle_open_system_registry_file functions with unset registry filenames
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_message_handle_open_input_default_filenames(
     void )
{
	libcerror_error_t *error         = NULL;
	message_handle_t *message_handle = NULL;
	int result                       = 0;

	/* Test error cases
	 */
	result = message_handle_open_input(
	          NULL,
	          "System",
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

	result = message_handle_initialize(
	          &message_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "message_handle",
	 message_handle );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test opening the input with unset registry filenames; the open functions
	 * act as no-ops and report success or unavailability
	 */
	result = message_handle_open_input(
	          message_handle,
	          "System",
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_open_software_registry_file(
	          message_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_open_system_registry_file(
	          message_handle,
	          "System",
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test opening the registry files with a non-existing registry directory name
	 */
	result = message_handle_set_registry_directory_name(
	          message_handle,
	          _SYSTEM_STRING( "non_existing_registry_directory" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_open_software_registry_file(
	          message_handle,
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

	result = message_handle_open_system_registry_file(
	          message_handle,
	          "System",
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

	result = message_handle_open_input(
	          message_handle,
	          "System",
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

	result = message_handle_free(
	          &message_handle,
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
	if( message_handle != NULL )
	{
		message_handle_free(
		 &message_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the message handle registry value retrieval functions with a synthetic registry file
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_message_handle_registry_values(
     void )
{
	libcerror_error_t *error         = NULL;
	message_handle_t *message_handle = NULL;
	system_character_t *value_string = NULL;
	size_t value_string_size         = 0;
	int result                       = 0;

#if defined( HAVE_EVTX_TEST_MEMORY )
	int number_of_malloc_fail_tests = 64;
	int test_number                = 0;
#endif

	/* Write the synthetic registry file
	 */
	result = evtx_test_tools_message_handle_write_registry_file(
	          "evtx_test_tools_message_handle_values.hive" );

	if( result != 1 )
	{
		goto on_error;
	}
	result = message_handle_initialize(
	          &message_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "message_handle",
	 message_handle );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_set_software_registry_filename(
	          message_handle,
	          _SYSTEM_STRING( "evtx_test_tools_message_handle_values.hive" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_open_software_registry_file(
	          message_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_set_system_registry_filename(
	          message_handle,
	          _SYSTEM_STRING( "evtx_test_tools_message_handle_values.hive" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_open_system_registry_file(
	          message_handle,
	          "System",
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test retrieving a value by event source from the first control set
	 */
	result = message_handle_get_value_by_event_source(
	          message_handle,
	          _SYSTEM_STRING( "TestEventSource1" ),
	          system_string_length(
	           _SYSTEM_STRING( "TestEventSource1" ) ),
	          _SYSTEM_STRING( "TestValue1" ),
	          system_string_length(
	           _SYSTEM_STRING( "TestValue1" ) ),
	          &value_string,
	          &value_string_size,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "value_string",
	 value_string );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( system_string_compare(
	     value_string,
	     _SYSTEM_STRING( "TestStringValue1" ),
	     system_string_length(
	      _SYSTEM_STRING( "TestStringValue1" ) ) ) != 0 )
	{
		EVTX_TEST_ASSERT_EQUAL_INT(
		 "value_string",
		 0,
		 1 );
	}
	memory_free(
	 value_string );

	value_string       = NULL;
	value_string_size  = 0;

	/* Test retrieving a value by event source from the second control set
	 */
	result = message_handle_get_value_by_event_source(
	          message_handle,
	          _SYSTEM_STRING( "TestEventSource2" ),
	          system_string_length(
	           _SYSTEM_STRING( "TestEventSource2" ) ),
	          _SYSTEM_STRING( "TestValue1" ),
	          system_string_length(
	           _SYSTEM_STRING( "TestValue1" ) ),
	          &value_string,
	          &value_string_size,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "value_string",
	 value_string );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( system_string_compare(
	     value_string,
	     _SYSTEM_STRING( "TestStringValue2" ),
	     system_string_length(
	      _SYSTEM_STRING( "TestStringValue2" ) ) ) != 0 )
	{
		EVTX_TEST_ASSERT_EQUAL_INT(
		 "value_string",
		 0,
		 1 );
	}
	memory_free(
	 value_string );

	value_string       = NULL;
	value_string_size  = 0;

	/* Test retrieving a value by provider identifier
	 */
	result = message_handle_get_value_by_provider_identifier(
	          message_handle,
	          _SYSTEM_STRING( "{11111111-1111-1111-1111-111111111111}" ),
	          system_string_length(
	           _SYSTEM_STRING( "{11111111-1111-1111-1111-111111111111}" ) ),
	          _SYSTEM_STRING( "TestValue" ),
	          system_string_length(
	           _SYSTEM_STRING( "TestValue" ) ),
	          &value_string,
	          &value_string_size,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "value_string",
	 value_string );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( system_string_compare(
	     value_string,
	     _SYSTEM_STRING( "TestProviderValue" ),
	     system_string_length(
	      _SYSTEM_STRING( "TestProviderValue" ) ) ) != 0 )
	{
		EVTX_TEST_ASSERT_EQUAL_INT(
		 "value_string",
		 0,
		 1 );
	}
	memory_free(
	 value_string );

	value_string       = NULL;
	value_string_size  = 0;

	/* Test retrieving a value for a non existing event source
	 */
	result = message_handle_get_value_by_event_source(
	          message_handle,
	          _SYSTEM_STRING( "NonExistingEventSource" ),
	          system_string_length(
	           _SYSTEM_STRING( "NonExistingEventSource" ) ),
	          _SYSTEM_STRING( "TestValue1" ),
	          system_string_length(
	           _SYSTEM_STRING( "TestValue1" ) ),
	          &value_string,
	          &value_string_size,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( HAVE_EVTX_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test message_handle_get_value_by_event_source with malloc failing
		 */
		evtx_test_malloc_attempts_before_fail = test_number;

		result = message_handle_get_value_by_event_source(
		          message_handle,
		          _SYSTEM_STRING( "TestEventSource1" ),
		          system_string_length(
		           _SYSTEM_STRING( "TestEventSource1" ) ),
		           _SYSTEM_STRING( "TestValue1" ),
		          system_string_length(
		           _SYSTEM_STRING( "TestValue1" ) ),
		           &value_string,
		           &value_string_size,
		           &error );

		if( evtx_test_malloc_attempts_before_fail != -1 )
		{
			evtx_test_malloc_attempts_before_fail = -1;
		}
		if( result != -1 )
		{
			break;
		}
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
#endif /* defined( HAVE_EVTX_TEST_MEMORY ) */

	if( value_string != NULL )
	{
		memory_free(
		 value_string );

		value_string = NULL;
	}
	value_string_size = 0;

#if defined( HAVE_EVTX_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test message_handle_get_value_by_provider_identifier with malloc failing
		 */
		evtx_test_malloc_attempts_before_fail = test_number;

		result = message_handle_get_value_by_provider_identifier(
		          message_handle,
		          _SYSTEM_STRING( "{11111111-1111-1111-1111-111111111111}" ),
		          system_string_length(
		           _SYSTEM_STRING( "{11111111-1111-1111-1111-111111111111}" ) ),
		           _SYSTEM_STRING( "TestValue" ),
		          system_string_length(
		           _SYSTEM_STRING( "TestValue" ) ),
		           &value_string,
		           &value_string_size,
		           &error );

		if( evtx_test_malloc_attempts_before_fail != -1 )
		{
			evtx_test_malloc_attempts_before_fail = -1;
		}
		if( result != -1 )
		{
			break;
		}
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
#endif /* defined( HAVE_EVTX_TEST_MEMORY ) */

	if( value_string != NULL )
	{
		memory_free(
		 value_string );

		value_string = NULL;
	}
	value_string_size = 0;

	result = message_handle_free(
	          &message_handle,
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
	if( value_string != NULL )
	{
		memory_free(
		 value_string );
	}
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( message_handle != NULL )
	{
		message_handle_free(
		 &message_handle,
		 &error );
	}
	return( 0 );
}

/* The provider identifier of the synthetic PE resource file manifest
 */
static const uint8_t evtx_test_tools_message_handle_provider_identifier[ 16 ] = {
	0xbc, 0x3b, 0x88, 0x67, 0x92, 0xd5, 0x02, 0x4d,
	0x8e, 0x29, 0x66, 0x90, 0x7f, 0xcb, 0x07, 0xd6
};

/* Tests the message handle resource file functions with a synthetic PE resource file
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_message_handle_resource_files(
     void )
{
	libcerror_error_t *error                      = NULL;
	message_handle_t *message_handle              = NULL;
	message_string_t *message_string              = NULL;
	resource_file_t *resource_file                = NULL;
	resource_file_t *resource_file_from_cache     = NULL;
	resource_file_t *mui_resource_file            = NULL;
	resource_file_t *mui_resource_file_from_cache = NULL;
	resource_file_t *provider_resource_file       = NULL;
	system_character_t *resource_file_path        = NULL;
	const system_character_t *expected_file_path  = NULL;
	uint8_t *pe_file_data                         = NULL;
	FILE *file_stream                             = NULL;
	size_t resource_file_path_size                = 0;
	size_t pe_file_data_size                      = 0;
	size_t fwrite_count                           = 0;
	int fclose_result                             = 0;
	int result                                    = 0;

#if defined( HAVE_EVTX_TEST_MEMORY )
	int number_of_malloc_fail_tests = 64;
	int test_number                = 0;
#endif

	/* Write the synthetic PE resource file
	 */
	pe_file_data = evtx_test_data_generate_pe_file(
	                &pe_file_data_size,
	                &error );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "pe_file_data",
	 pe_file_data );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	file_stream = fopen(
	               "evtx_test_tools_message_handle_pe.dll",
	               "wb" );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	fwrite_count = fwrite(
	                pe_file_data,
	                1,
	                pe_file_data_size,
	                file_stream );

	EVTX_TEST_ASSERT_EQUAL_SIZE(
	 "fwrite_count",
	 fwrite_count,
	 pe_file_data_size );

	fclose_result = fclose(
	                 file_stream );

	file_stream = NULL;

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "fclose_result",
	 fclose_result,
	 0 );

	memory_free(
	 pe_file_data );

	pe_file_data = NULL;

	/* Write the synthetic registry file
	 */
	result = evtx_test_tools_message_handle_write_registry_file(
	          "evtx_test_tools_message_handle_resources.hive" );

	if( result != 1 )
	{
		goto on_error;
	}
	result = message_handle_initialize(
	          &message_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "message_handle",
	 message_handle );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_set_software_registry_filename(
	          message_handle,
	          _SYSTEM_STRING( "evtx_test_tools_message_handle_resources.hive" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_open_software_registry_file(
	          message_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test the resource file path for a non existing file
	 */
	result = message_handle_get_resource_file_path(
	          message_handle,
	          _SYSTEM_STRING( "NonExistingResourceFile.dll" ),
	          system_string_length(
	           _SYSTEM_STRING( "NonExistingResourceFile.dll" ) ),
	          NULL,
	          0,
	          &resource_file_path,
	          &resource_file_path_size,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "resource_file_path",
	 resource_file_path );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( system_string_compare(
	     resource_file_path,
	     _SYSTEM_STRING( "." ),
	     system_string_length(
	      _SYSTEM_STRING( "." ) ) ) != 0 )
	{
		EVTX_TEST_ASSERT_EQUAL_INT(
		 "resource_file_path",
		 0,
		 1 );
	}
	memory_free(
	 resource_file_path );

	resource_file_path       = NULL;
	resource_file_path_size  = 0;

	/* Test the resource file path for an existing file
	 */
	result = message_handle_get_resource_file_path(
	          message_handle,
	          _SYSTEM_STRING( "evtx_test_tools_message_handle_pe.dll" ),
	          system_string_length(
	           _SYSTEM_STRING( "evtx_test_tools_message_handle_pe.dll" ) ),
	          NULL,
	          0,
	          &resource_file_path,
	          &resource_file_path_size,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "resource_file_path",
	 resource_file_path );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( WINAPI ) || defined( __MINGW32__ )
	expected_file_path = _SYSTEM_STRING( ".\\evtx_test_tools_message_handle_pe.dll" );
#else
	expected_file_path = _SYSTEM_STRING( "./evtx_test_tools_message_handle_pe.dll" );
#endif
	if( system_string_compare(
	     resource_file_path,
	     expected_file_path,
	     system_string_length(
	      expected_file_path ) ) != 0 )
	{
		EVTX_TEST_ASSERT_EQUAL_INT(
		 "resource_file_path",
		 0,
		 1 );
	}
	memory_free(
	 resource_file_path );

	resource_file_path       = NULL;
	resource_file_path_size  = 0;

	/* Test the resource file path with a %SystemRoot% segment
	 */
	result = message_handle_get_resource_file_path(
	          message_handle,
	          _SYSTEM_STRING( "%SystemRoot%\\evtx_test_resource_file.dll" ),
	          system_string_length(
	           _SYSTEM_STRING( "%SystemRoot%\\evtx_test_resource_file.dll" ) ),
	          NULL,
	          0,
	          &resource_file_path,
	          &resource_file_path_size,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "resource_file_path",
	 resource_file_path );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	memory_free(
	 resource_file_path );

	resource_file_path       = NULL;
	resource_file_path_size  = 0;

	/* Test the resource file path with a language string
	 */
	result = message_handle_get_resource_file_path(
	          message_handle,
	          _SYSTEM_STRING( "evtx_test_tools_message_handle_pe.dll" ),
	          system_string_length(
	           _SYSTEM_STRING( "evtx_test_tools_message_handle_pe.dll" ) ),
	          _SYSTEM_STRING( "en-US" ),
	          system_string_length(
	           _SYSTEM_STRING( "en-US" ) ),
	          &resource_file_path,
	          &resource_file_path_size,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "resource_file_path",
	 resource_file_path );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	memory_free(
	 resource_file_path );

	resource_file_path       = NULL;
	resource_file_path_size  = 0;

	/* Test the resource file path with a resource files path
	 */
	result = message_handle_set_resource_files_path(
	          message_handle,
	          _SYSTEM_STRING( ".." ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_get_resource_file_path(
	          message_handle,
	          _SYSTEM_STRING( "evtx_test_tools_message_handle_pe.dll" ),
	          system_string_length(
	           _SYSTEM_STRING( "evtx_test_tools_message_handle_pe.dll" ) ),
	          NULL,
	          0,
	          &resource_file_path,
	          &resource_file_path_size,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "resource_file_path",
	 resource_file_path );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( system_string_compare(
	     resource_file_path,
	     _SYSTEM_STRING( ".." ),
	     system_string_length(
	      _SYSTEM_STRING( ".." ) ) ) != 0 )
	{
		EVTX_TEST_ASSERT_EQUAL_INT(
		 "resource_file_path",
		 0,
		 1 );
	}
	memory_free(
	 resource_file_path );

	resource_file_path       = NULL;
	resource_file_path_size  = 0;

	/* Test retrieving a resource file
	 */
	result = message_handle_get_resource_file(
	          message_handle,
	          _SYSTEM_STRING( "evtx_test_tools_message_handle_pe.dll" ),
	          system_string_length(
	           _SYSTEM_STRING( "evtx_test_tools_message_handle_pe.dll" ) ),
	          _SYSTEM_STRING( "evtx_test_tools_message_handle_pe.dll" ),
	          &resource_file,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "resource_file",
	 resource_file );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test retrieving a resource file from the cache
	 */
	result = message_handle_get_resource_file_from_cache(
	          message_handle,
	          _SYSTEM_STRING( "evtx_test_tools_message_handle_pe.dll" ),
	          system_string_length(
	           _SYSTEM_STRING( "evtx_test_tools_message_handle_pe.dll" ) ),
	          &resource_file_from_cache,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "resource_file_from_cache",
	 resource_file_from_cache );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test retrieving a message string from a resource file
	 */
	result = message_handle_get_message_string_from_resource_file(
	          message_handle,
	          _SYSTEM_STRING( "evtx_test_tools_message_handle_pe.dll" ),
	          system_string_length(
	           _SYSTEM_STRING( "evtx_test_tools_message_handle_pe.dll" ) ),
	          (uint32_t) 0x00000001,
	          &message_string,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "message_string",
	 message_string );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( system_string_compare(
	     message_string->string,
	     _SYSTEM_STRING( "A test value\r\n" ),
	     system_string_length(
	      _SYSTEM_STRING( "A test value\r\n" ) ) ) != 0 )
	{
		EVTX_TEST_ASSERT_EQUAL_INT(
		 "message_string->string",
		 0,
		 1 );
	}
	/* Test retrieving a MUI resource file
	 */
	result = message_handle_get_mui_resource_file(
	          message_handle,
	          _SYSTEM_STRING( "evtx_test_tools_message_handle_pe.dll" ),
	          system_string_length(
	           _SYSTEM_STRING( "evtx_test_tools_message_handle_pe.dll" ) ),
	          _SYSTEM_STRING( "evtx_test_tools_message_handle_pe.dll" ),
	          &mui_resource_file,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "mui_resource_file",
	 mui_resource_file );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test retrieving a MUI resource file from the cache
	 */
	result = message_handle_get_mui_resource_file_from_cache(
	          message_handle,
	          _SYSTEM_STRING( "evtx_test_tools_message_handle_pe.dll" ),
	          system_string_length(
	           _SYSTEM_STRING( "evtx_test_tools_message_handle_pe.dll" ) ),
	          &mui_resource_file_from_cache,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "mui_resource_file_from_cache",
	 mui_resource_file_from_cache );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test retrieving a resource file by provider identifier
	 */
	result = message_handle_get_resource_file_by_provider_identifier(
	          message_handle,
	          _SYSTEM_STRING( "evtx_test_tools_message_handle_pe.dll" ),
	          system_string_length(
	           _SYSTEM_STRING( "evtx_test_tools_message_handle_pe.dll" ) ),
	          evtx_test_tools_message_handle_provider_identifier,
	          sizeof( evtx_test_tools_message_handle_provider_identifier ),
	          &provider_resource_file,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "provider_resource_file",
	 provider_resource_file );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( HAVE_EVTX_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test message_handle_get_resource_file_path with malloc failing
		 */
		evtx_test_malloc_attempts_before_fail = test_number;

		result = message_handle_get_resource_file_path(
		          message_handle,
		          _SYSTEM_STRING( "evtx_test_tools_message_handle_pe.dll" ),
		          system_string_length(
		           _SYSTEM_STRING( "evtx_test_tools_message_handle_pe.dll" ) ),
		           NULL,
		           0,
		           &resource_file_path,
		           &resource_file_path_size,
		           &error );

		if( evtx_test_malloc_attempts_before_fail != -1 )
		{
			evtx_test_malloc_attempts_before_fail = -1;
		}
		if( result != -1 )
		{
			break;
		}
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
#endif /* defined( HAVE_EVTX_TEST_MEMORY ) */

	resource_file                = NULL;
	resource_file_from_cache     = NULL;
	mui_resource_file            = NULL;
	mui_resource_file_from_cache = NULL;
	provider_resource_file       = NULL;
	message_string               = NULL;

#if defined( HAVE_EVTX_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test message_handle_get_resource_file with malloc failing
		 */
		evtx_test_malloc_attempts_before_fail = test_number;

		result = message_handle_get_resource_file(
		          message_handle,
		          _SYSTEM_STRING( "evtx_test_tools_message_handle_pe.dll" ),
		          system_string_length(
		           _SYSTEM_STRING( "evtx_test_tools_message_handle_pe.dll" ) ),
		           _SYSTEM_STRING( "evtx_test_tools_message_handle_pe.dll" ),
		           &resource_file,
		           &error );

		if( evtx_test_malloc_attempts_before_fail != -1 )
		{
			evtx_test_malloc_attempts_before_fail = -1;
		}
		if( result != -1 )
		{
			break;
		}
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
#endif /* defined( HAVE_EVTX_TEST_MEMORY ) */

#if defined( HAVE_EVTX_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test message_handle_get_resource_file_from_cache with malloc failing
		 */
		evtx_test_malloc_attempts_before_fail = test_number;

		result = message_handle_get_resource_file_from_cache(
		          message_handle,
		          _SYSTEM_STRING( "evtx_test_tools_message_handle_pe.dll" ),
		          system_string_length(
		           _SYSTEM_STRING( "evtx_test_tools_message_handle_pe.dll" ) ),
		           &resource_file_from_cache,
		           &error );

		if( evtx_test_malloc_attempts_before_fail != -1 )
		{
			evtx_test_malloc_attempts_before_fail = -1;
		}
		if( result != -1 )
		{
			break;
		}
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
#endif /* defined( HAVE_EVTX_TEST_MEMORY ) */

#if defined( HAVE_EVTX_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test message_handle_get_message_string_from_resource_file with malloc failing
		 */
		evtx_test_malloc_attempts_before_fail = test_number;

		result = message_handle_get_message_string_from_resource_file(
		          message_handle,
		          _SYSTEM_STRING( "evtx_test_tools_message_handle_pe.dll" ),
		          system_string_length(
		           _SYSTEM_STRING( "evtx_test_tools_message_handle_pe.dll" ) ),
		           (uint32_t) 0x00000001,
		           &message_string,
		           &error );

		if( evtx_test_malloc_attempts_before_fail != -1 )
		{
			evtx_test_malloc_attempts_before_fail = -1;
		}
		if( result != -1 )
		{
			break;
		}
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
#endif /* defined( HAVE_EVTX_TEST_MEMORY ) */

#if defined( HAVE_EVTX_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test message_handle_get_mui_resource_file with malloc failing
		 */
		evtx_test_malloc_attempts_before_fail = test_number;

		result = message_handle_get_mui_resource_file(
		          message_handle,
		          _SYSTEM_STRING( "evtx_test_tools_message_handle_pe.dll" ),
		          system_string_length(
		           _SYSTEM_STRING( "evtx_test_tools_message_handle_pe.dll" ) ),
		           _SYSTEM_STRING( "evtx_test_tools_message_handle_pe.dll" ),
		           &mui_resource_file,
		           &error );

		if( evtx_test_malloc_attempts_before_fail != -1 )
		{
			evtx_test_malloc_attempts_before_fail = -1;
		}
		if( result != -1 )
		{
			break;
		}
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
#endif /* defined( HAVE_EVTX_TEST_MEMORY ) */

#if defined( HAVE_EVTX_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test message_handle_get_mui_resource_file_from_cache with malloc failing
		 */
		evtx_test_malloc_attempts_before_fail = test_number;

		result = message_handle_get_mui_resource_file_from_cache(
		          message_handle,
		          _SYSTEM_STRING( "evtx_test_tools_message_handle_pe.dll" ),
		          system_string_length(
		           _SYSTEM_STRING( "evtx_test_tools_message_handle_pe.dll" ) ),
		           &mui_resource_file_from_cache,
		           &error );

		if( evtx_test_malloc_attempts_before_fail != -1 )
		{
			evtx_test_malloc_attempts_before_fail = -1;
		}
		if( result != -1 )
		{
			break;
		}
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
#endif /* defined( HAVE_EVTX_TEST_MEMORY ) */

#if defined( HAVE_EVTX_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test message_handle_get_resource_file_by_provider_identifier with malloc failing
		 */
		evtx_test_malloc_attempts_before_fail = test_number;

		result = message_handle_get_resource_file_by_provider_identifier(
		          message_handle,
		          _SYSTEM_STRING( "evtx_test_tools_message_handle_pe.dll" ),
		          system_string_length(
		           _SYSTEM_STRING( "evtx_test_tools_message_handle_pe.dll" ) ),
		           evtx_test_tools_message_handle_provider_identifier,
		           sizeof( evtx_test_tools_message_handle_provider_identifier ),
		           &provider_resource_file,
		           &error );

		if( evtx_test_malloc_attempts_before_fail != -1 )
		{
			evtx_test_malloc_attempts_before_fail = -1;
		}
		if( result != -1 )
		{
			break;
		}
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
#endif /* defined( HAVE_EVTX_TEST_MEMORY ) */

	result = message_handle_free(
	          &message_handle,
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
	if( resource_file_path != NULL )
	{
		memory_free(
		 resource_file_path );
	}
	if( pe_file_data != NULL )
	{
		memory_free(
		 pe_file_data );
	}
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( message_handle != NULL )
	{
		message_handle_free(
		 &message_handle,
		 &error );
	}
	return( 0 );
}

/* Writes generated data to a file
 * Returns 1 if successful or 0 if not
 */
static int evtx_test_tools_message_handle_write_file(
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

/* Resolves values and message strings using the synthetic registry and PE resource files
 * Returns 1 if successful, 0 if a value or message string is not available or -1 on error
 */
static int evtx_test_tools_message_handle_resolve_messages(
            const system_character_t *registry_filename,
            libcerror_error_t **error )
{
	message_handle_t *message_handle = NULL;
	message_string_t *message_string = NULL;
	resource_file_t *resource_file   = NULL;
	system_character_t *value_string = NULL;
	size_t value_string_size         = 0;
	int is_available                 = 1;
	int result                       = 0;

	result = message_handle_initialize(
	          &message_handle,
	          error );
	if( result != 1 )
	{
		goto on_error;
	}
	if( registry_filename != NULL )
	{
		result = message_handle_set_software_registry_filename(
		          message_handle,
		          registry_filename,
		          error );

		if( result != 1 )
		{
			goto on_error;
		}
		result = message_handle_set_system_registry_filename(
		          message_handle,
		          registry_filename,
		          error );

		if( result != 1 )
		{
			goto on_error;
		}
	}
	else
	{
		result = message_handle_set_registry_directory_name(
		          message_handle,
		          _SYSTEM_STRING( "." ),
		          error );

		if( result != 1 )
		{
			goto on_error;
		}
	}
	result = message_handle_open_input(
	          message_handle,
	          "System",
	          error );
	if( result != 1 )
	{
		goto on_error;
	}
	result = message_handle_get_value_by_event_source(
	          message_handle,
	          _SYSTEM_STRING( "TestEventSource1" ),
	          system_string_length(
	           _SYSTEM_STRING( "TestEventSource1" ) ),
	          _SYSTEM_STRING( "EventMessageFile" ),
	          system_string_length(
	           _SYSTEM_STRING( "EventMessageFile" ) ),
	          &value_string,
	          &value_string_size,
	          error );
	if( result == -1 )
	{
		goto on_error;
	}
	if( ( result == 0 )
	 || ( value_string == NULL )
	 || ( system_string_compare(
	       value_string,
	       _SYSTEM_STRING( "evtx_test_event_message_file.dll" ),
	       system_string_length(
	        _SYSTEM_STRING( "evtx_test_event_message_file.dll" ) ) + 1 ) != 0 ) )
	{
		is_available = 0;
	}
	if( value_string != NULL )
	{
		memory_free(
		 value_string );

		value_string = NULL;
	}
	result = message_handle_get_value_by_provider_identifier(
	          message_handle,
	          _SYSTEM_STRING( "{11111111-1111-1111-1111-111111111111}" ),
	          system_string_length(
	           _SYSTEM_STRING( "{11111111-1111-1111-1111-111111111111}" ) ),
	          _SYSTEM_STRING( "MessageFileName" ),
	          system_string_length(
	           _SYSTEM_STRING( "MessageFileName" ) ),
	          &value_string,
	          &value_string_size,
	          error );
	if( result == -1 )
	{
		goto on_error;
	}
	if( ( result == 0 )
	 || ( value_string == NULL )
	 || ( system_string_compare(
	       value_string,
	       _SYSTEM_STRING( "evtx_test_message_file.dll" ),
	       system_string_length(
	        _SYSTEM_STRING( "evtx_test_message_file.dll" ) ) + 1 ) != 0 ) )
	{
		is_available = 0;
	}
	if( value_string != NULL )
	{
		memory_free(
		 value_string );

		value_string = NULL;
	}
	result = message_handle_get_message_string(
	          message_handle,
	          _SYSTEM_STRING( "evtx_test_message_file.dll;evtx_test_event_message_file.dll" ),
	          system_string_length(
	           _SYSTEM_STRING( "evtx_test_message_file.dll;evtx_test_event_message_file.dll" ) ),
	          0x00000001UL,
	          &message_string,
	          error );
	if( result == -1 )
	{
		goto on_error;
	}
	if( ( result == 0 )
	 || ( message_string == NULL ) )
	{
		is_available = 0;
	}
	result = message_handle_get_resource_file_by_provider_identifier(
	          message_handle,
	          _SYSTEM_STRING( "evtx_test_resource_file.dll" ),
	          system_string_length(
	           _SYSTEM_STRING( "evtx_test_resource_file.dll" ) ),
	          evtx_test_tools_message_handle_provider_identifier,
	          16,
	          &resource_file,
	          error );
	if( result == -1 )
	{
		goto on_error;
	}
	else if( result == 0 )
	{
		is_available = 0;
	}
	/* The resource files are managed by the message handle caches
	 */
	resource_file = NULL;

	result = message_handle_get_mui_resource_file(
	          message_handle,
	          _SYSTEM_STRING( "evtx_test_message_file.dll" ),
	          system_string_length(
	           _SYSTEM_STRING( "evtx_test_message_file.dll" ) ),
	          _SYSTEM_STRING( "evtx_test_message_file.dll" ),
	          &resource_file,
	          error );
	if( result == -1 )
	{
		goto on_error;
	}
	else if( result == 0 )
	{
		is_available = 0;
	}
	result = message_handle_close_input(
	          message_handle,
	          error );
	if( result != 0 )
	{
		goto on_error;
	}
	result = message_handle_free(
	          &message_handle,
	          error );
	if( result != 1 )
	{
		goto on_error;
	}
	return( is_available );

on_error:
	if( value_string != NULL )
	{
		memory_free(
		 value_string );
	}
	if( message_handle != NULL )
	{
		message_handle_free(
		 &message_handle,
		 NULL );
	}
	return( -1 );
}

/* Tests resolving messages with failing memory functions
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_message_handle_resolve_messages_memory_failures(
     void )
{
	const char *filenames[ 5 ] = {
		"evtx_test_resource_file.dll",
		"evtx_test_message_file.dll",
		"evtx_test_event_message_file.dll",
		"SOFTWARE",
		"SYSTEM" };

	const system_character_t *registry_filename = NULL;
	libcerror_error_t *error                    = NULL;
	uint8_t *pe_file_data                       = NULL;
	uint8_t *registry_file_data                 = NULL;
	size_t pe_file_data_size                    = 0;
	size_t registry_file_data_size              = 0;
	int file_index                              = 0;
	int result                                  = 0;
	int variant                                 = 0;

#if defined( HAVE_EVTX_TEST_MEMORY )
	int *attempts_before_fail                   = NULL;
	int function_index                          = 0;
	int test_number                             = 0;
	int triggered                               = 0;
#endif

	pe_file_data = evtx_test_data_generate_pe_file(
	                &pe_file_data_size,
	                &error );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "pe_file_data",
	 pe_file_data );

	registry_file_data = evtx_test_data_generate_registry_file(
	                      &registry_file_data_size,
	                      &error );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "registry_file_data",
	 registry_file_data );

	for( file_index = 0;
	     file_index < 5;
	     file_index++ )
	{
		result = evtx_test_tools_message_handle_write_file(
		          filenames[ file_index ],
		          ( file_index < 3 ) ? pe_file_data : registry_file_data,
		          ( file_index < 3 ) ? pe_file_data_size : registry_file_data_size );

		EVTX_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	/* Variant 0 uses registry filenames and variant 1 a registry directory name
	 */
	for( variant = 0;
	     variant < 2;
	     variant++ )
	{
		registry_filename = ( variant == 0 ) ? _SYSTEM_STRING( "SOFTWARE" ) : NULL;

		result = evtx_test_tools_message_handle_resolve_messages(
		          registry_filename,
		          &error );

		EVTX_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		EVTX_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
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

			result = evtx_test_tools_message_handle_resolve_messages(
			          _SYSTEM_STRING( "SOFTWARE" ),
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

	for( file_index = 0;
	     file_index < 5;
	     file_index++ )
	{
		remove(
		 filenames[ file_index ] );
	}
	memory_free(
	 registry_file_data );

	memory_free(
	 pe_file_data );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	for( file_index = 0;
	     file_index < 5;
	     file_index++ )
	{
		remove(
		 filenames[ file_index ] );
	}
	if( registry_file_data != NULL )
	{
		memory_free(
		 registry_file_data );
	}
	if( pe_file_data != NULL )
	{
		memory_free(
		 pe_file_data );
	}
	return( 0 );
}

/* Tests the argument checks of the message handle functions
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_message_handle_argument_errors(
     void )
{
	uint8_t identifier[ 16 ];

	libcerror_error_t *error         = NULL;
	message_handle_t *message_handle = NULL;
	message_string_t *message_string = NULL;
	system_character_t *path         = NULL;
	system_character_t *value_string = NULL;
	size_t size                      = 0;
	int result                       = 0;

	result = message_handle_initialize(
	          &message_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = message_handle_get_value_by_event_source(
	          message_handle,
	          _SYSTEM_STRING( "Test" ),
	          4,
	          _SYSTEM_STRING( "Test" ),
	          4,
	          NULL,
	          &size,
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

	value_string = (system_character_t *) message_handle;

	result = message_handle_get_value_by_event_source(
	          message_handle,
	          _SYSTEM_STRING( "Test" ),
	          4,
	          _SYSTEM_STRING( "Test" ),
	          4,
	          &value_string,
	          &size,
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

	value_string = NULL;

	result = message_handle_get_value_by_event_source(
	          message_handle,
	          _SYSTEM_STRING( "Test" ),
	          4,
	          _SYSTEM_STRING( "Test" ),
	          4,
	          &value_string,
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

	result = message_handle_get_value_by_provider_identifier(
	          message_handle,
	          _SYSTEM_STRING( "Test" ),
	          4,
	          _SYSTEM_STRING( "Test" ),
	          4,
	          NULL,
	          &size,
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

	value_string = (system_character_t *) message_handle;

	result = message_handle_get_value_by_provider_identifier(
	          message_handle,
	          _SYSTEM_STRING( "Test" ),
	          4,
	          _SYSTEM_STRING( "Test" ),
	          4,
	          &value_string,
	          &size,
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

	value_string = NULL;

	result = message_handle_get_value_by_provider_identifier(
	          message_handle,
	          _SYSTEM_STRING( "Test" ),
	          4,
	          _SYSTEM_STRING( "Test" ),
	          4,
	          &value_string,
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

	result = message_handle_get_resource_file_path(
	          message_handle,
	          _SYSTEM_STRING( "a.dll" ),
	          5,
	          NULL,
	          0,
	          &path,
	          &size,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = libcerror_error_matches(
	          error,
	          LIBCERROR_ERROR_DOMAIN_RUNTIME,
	          LIBCERROR_RUNTIME_ERROR_VALUE_MISSING );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	libcerror_error_free(
	 &error );

	/* The system root path is not dereferenced
	 */
	message_handle->system_root_path      = (system_character_t *) message_handle;
	message_handle->system_root_path_size = 0;

	result = message_handle_get_resource_file_path(
	          message_handle,
	          _SYSTEM_STRING( "a.dll" ),
	          5,
	          NULL,
	          0,
	          &path,
	          &size,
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

	message_handle->system_root_path_size = 11;

	result = message_handle_get_resource_file_path(
	          message_handle,
	          NULL,
	          5,
	          NULL,
	          0,
	          &path,
	          &size,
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

	result = message_handle_get_resource_file_path(
	          message_handle,
	          _SYSTEM_STRING( "a.dll" ),
	          0,
	          NULL,
	          0,
	          &path,
	          &size,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = libcerror_error_matches(
	          error,
	          LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
	          LIBCERROR_ARGUMENT_ERROR_VALUE_ZERO_OR_LESS );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	libcerror_error_free(
	 &error );

	result = message_handle_get_resource_file_path(
	          message_handle,
	          _SYSTEM_STRING( "a.dll" ),
	          (size_t) SSIZE_MAX + 1,
	          NULL,
	          0,
	          &path,
	          &size,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = libcerror_error_matches(
	          error,
	          LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
	          LIBCERROR_ARGUMENT_ERROR_VALUE_EXCEEDS_MAXIMUM );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	libcerror_error_free(
	 &error );

	result = message_handle_get_resource_file_path(
	          message_handle,
	          _SYSTEM_STRING( "a.dll" ),
	          5,
	          _SYSTEM_STRING( "a.dll" ),
	          (size_t) SSIZE_MAX + 1,
	          &path,
	          &size,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = libcerror_error_matches(
	          error,
	          LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
	          LIBCERROR_ARGUMENT_ERROR_VALUE_EXCEEDS_MAXIMUM );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	libcerror_error_free(
	 &error );

	result = message_handle_get_resource_file_path(
	          message_handle,
	          _SYSTEM_STRING( "a.dll" ),
	          5,
	          NULL,
	          0,
	          NULL,
	          &size,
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

	result = message_handle_get_resource_file_path(
	          message_handle,
	          _SYSTEM_STRING( "a.dll" ),
	          5,
	          NULL,
	          0,
	          &path,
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

	path = (system_character_t *) message_handle;

	result = message_handle_get_resource_file_path(
	          message_handle,
	          _SYSTEM_STRING( "a.dll" ),
	          5,
	          NULL,
	          0,
	          &path,
	          &size,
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

	path                                  = NULL;
	message_handle->system_root_path      = NULL;
	message_handle->system_root_path_size = 0;

	result = message_handle_get_resource_file(
	          message_handle,
	          _SYSTEM_STRING( "a.dll" ),
	          5,
	          _SYSTEM_STRING( "a.dll" ),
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

	result = message_handle_get_resource_file_from_cache(
	          message_handle,
	          _SYSTEM_STRING( "a.dll" ),
	          5,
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

	result = message_handle_get_mui_resource_file(
	          message_handle,
	          _SYSTEM_STRING( "a.dll" ),
	          5,
	          _SYSTEM_STRING( "a.dll" ),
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

	result = message_handle_get_mui_resource_file_from_cache(
	          message_handle,
	          _SYSTEM_STRING( "a.dll" ),
	          5,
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

	result = message_handle_get_message_string_from_resource_file(
	          message_handle,
	          NULL,
	          5,
	          1,
	          &message_string,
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

	result = message_handle_get_message_string_from_resource_file(
	          message_handle,
	          _SYSTEM_STRING( "a.dll" ),
	          (size_t) SSIZE_MAX + 1,
	          1,
	          &message_string,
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

	result = message_handle_get_message_string_from_resource_file(
	          message_handle,
	          _SYSTEM_STRING( "a.dll" ),
	          5,
	          1,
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

	result = message_handle_get_message_string(
	          message_handle,
	          _SYSTEM_STRING( "a.dll" ),
	          5,
	          1,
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

	result = message_handle_get_resource_file_by_provider_identifier(
	          message_handle,
	          _SYSTEM_STRING( "a.dll" ),
	          5,
	          identifier,
	          16,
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

	EVTX_TEST_ASSERT_IS_NULL(
	 "path",
	 path );

	EVTX_TEST_ASSERT_IS_NULL(
	 "value_string",
	 value_string );

	EVTX_TEST_ASSERT_IS_NULL(
	 "message_string",
	 message_string );

	EVTX_TEST_ASSERT_EQUAL_SIZE(
	 "size",
	 size,
	 (size_t) 0 );

	result = message_handle_free(
	          &message_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( message_handle != NULL )
	{
		message_handle->system_root_path = NULL;

		message_handle_free(
		 &message_handle,
		 NULL );
	}
	return( 0 );
}

/* Creates a message handle that uses a registry file as the software and system registry file
 * Returns 1 if successful or -1 on error
 */
static int evtx_test_tools_message_handle_initialize_with_registry_file(
            message_handle_t **message_handle,
            const system_character_t *registry_filename,
            libcerror_error_t **error )
{
	if( message_handle_initialize(
	     message_handle,
	     error ) != 1 )
	{
		return( -1 );
	}
	if( ( message_handle_set_software_registry_filename(
	       *message_handle,
	       registry_filename,
	       error ) != 1 )
	 || ( message_handle_set_system_registry_filename(
	       *message_handle,
	       registry_filename,
	       error ) != 1 ) )
	{
		message_handle_free(
		 message_handle,
		 NULL );

		return( -1 );
	}
	return( 1 );
}

/* Changes a value of the synthetic registry file, field 0 is the data size and field 1 the value type
 * Returns the number of changed values
 */
static int evtx_test_tools_message_handle_patch_value(
            uint8_t *file_data,
            size_t file_data_size,
            const char *value_name,
            int field,
            uint32_t value_32bit )
{
	size_t data_offset   = 0;
	size_t name_length   = 0;
	int number_of_values = 0;

	name_length = narrow_string_length(
	               value_name );

	/* The value name is stored at offset 20 of a "vk" value key
	 */
	for( data_offset = 20;
	     ( data_offset + name_length ) <= file_data_size;
	     data_offset++ )
	{
		if( ( file_data[ data_offset - 20 ] == (uint8_t) 'v' )
		 && ( file_data[ data_offset - 19 ] == (uint8_t) 'k' )
		 && ( file_data[ data_offset - 18 ] == (uint8_t) name_length )
		 && ( memory_compare(
		       &( file_data[ data_offset ] ),
		       value_name,
		       name_length ) == 0 ) )
		{
			byte_stream_copy_from_uint32_little_endian(
			 &( file_data[ data_offset - 20 + ( ( field == 0 ) ? 4 : 12 ) ] ),
			 value_32bit );

			number_of_values++;
		}
	}
	return( number_of_values );
}

/* Tests reading registry values with an unexpected type or size
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_message_handle_damaged_registry_values(
     void )
{
	const char *value_names[ 3 ] = {
		"SystemRoot",
		"EventMessageFile",
		"MessageFileName" };

	libcerror_error_t *error         = NULL;
	message_handle_t *message_handle = NULL;
	system_character_t *value_string = NULL;
	uint8_t *file_data               = NULL;
	size_t data_offset               = 0;
	size_t file_data_size            = 0;
	size_t value_string_size         = 0;
	int expected_result              = 0;
	int result                       = 0;
	int variant                      = 0;

#if defined( HAVE_EVTX_TEST_MEMORY )
	int *attempts_before_fail        = NULL;
	int test_number                  = 0;
	int triggered                    = 0;
#endif

	/* Variants 0 to 2 have a binary data value type and variants 3 to 5 have no value data
	 */
	for( variant = 0;
	     variant < 6;
	     variant++ )
	{
		file_data = evtx_test_data_generate_registry_file(
		             &file_data_size,
		             &error );

		EVTX_TEST_ASSERT_IS_NOT_NULL(
		 "file_data",
		 file_data );

		result = evtx_test_tools_message_handle_patch_value(
		          file_data,
		          file_data_size,
		          value_names[ variant % 3 ],
		          ( variant < 3 ) ? 1 : 0,
		          ( variant < 3 ) ? (uint32_t) 3 : (uint32_t) 0 );

		EVTX_TEST_ASSERT_GREATER_THAN_INT(
		 "result",
		 result,
		 0 );

		result = evtx_test_tools_message_handle_write_file(
		          "evtx_test_values.hive",
		          file_data,
		          file_data_size );

		EVTX_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		memory_free(
		 file_data );

		file_data = NULL;

		result = evtx_test_tools_message_handle_initialize_with_registry_file(
		          &message_handle,
		          _SYSTEM_STRING( "evtx_test_values.hive" ),
		          &error );

		EVTX_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = message_handle_open_input(
		          message_handle,
		          "System",
		          &error );

		/* A SystemRoot value that is not a string cannot be read
		 */
		expected_result = ( variant == 0 ) ? -1 : 1;

		EVTX_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 expected_result );

		if( variant == 3 )
		{
			/* The default system root path is used instead
			 */
			EVTX_TEST_ASSERT_EQUAL_SIZE(
			 "message_handle->system_root_path_size",
			 message_handle->system_root_path_size,
			 (size_t) 11 );
		}
		else if( ( variant % 3 ) == 1 )
		{
			result = message_handle_get_value_by_event_source(
			          message_handle,
			          _SYSTEM_STRING( "TestEventSource1" ),
			          16,
			          _SYSTEM_STRING( "EventMessageFile" ),
			          16,
			          &value_string,
			          &value_string_size,
			          &error );

			EVTX_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			EVTX_TEST_ASSERT_IS_NULL(
			 "value_string",
			 value_string );
		}
		else if( ( variant % 3 ) == 2 )
		{
			result = message_handle_get_value_by_provider_identifier(
			          message_handle,
			          _SYSTEM_STRING( "{11111111-1111-1111-1111-111111111111}" ),
			          38,
			          _SYSTEM_STRING( "MessageFileName" ),
			          15,
			          &value_string,
			          &value_string_size,
			          &error );

			EVTX_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			EVTX_TEST_ASSERT_IS_NULL(
			 "value_string",
			 value_string );
		}
		if( error != NULL )
		{
			libcerror_error_free(
			 &error );
		}
		result = message_handle_free(
		          &message_handle,
		          &error );

		EVTX_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	/* Test a SystemRoot value that is not an absolute path, the default is used instead
	 */
	file_data = evtx_test_data_generate_registry_file(
	             &file_data_size,
	             &error );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "file_data",
	 file_data );

	/* Change the UTF-16 little-endian string "C:\\Windows" into "C;\\Windows"
	 */
	for( data_offset = 0;
	     ( data_offset + 8 ) <= file_data_size;
	     data_offset++ )
	{
		if( memory_compare(
		     &( file_data[ data_offset ] ),
		     "C\0:\0\\\0W\0",
		     8 ) == 0 )
		{
			file_data[ data_offset + 2 ] = (uint8_t) ';';
		}
	}
	result = evtx_test_tools_message_handle_write_file(
	          "evtx_test_values.hive",
	          file_data,
	          file_data_size );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memory_free(
	 file_data );

	file_data = NULL;

	result = message_handle_initialize(
	          &message_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = message_handle_set_software_registry_filename(
	          message_handle,
	          _SYSTEM_STRING( "evtx_test_values.hive" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = message_handle_open_software_registry_file(
	          message_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = system_string_compare(
	          message_handle->system_root_path,
	          _SYSTEM_STRING( "C:\\Windows" ),
	          11 );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = message_handle_free(
	          &message_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( HAVE_EVTX_TEST_MEMORY )

	/* Test building the default system root path with failing memory functions
	 */
	file_data = evtx_test_data_generate_registry_file(
	             &file_data_size,
	             &error );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "file_data",
	 file_data );

	result = evtx_test_tools_message_handle_patch_value(
	          file_data,
	          file_data_size,
	          "SystemRoot",
	          0,
	          0 );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = evtx_test_tools_message_handle_write_file(
	          "evtx_test_values.hive",
	          file_data,
	          file_data_size );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memory_free(
	 file_data );

	file_data = NULL;

	for( variant = 0;
	     variant < 2;
	     variant++ )
	{
		attempts_before_fail = ( variant == 0 ) ? &evtx_test_malloc_attempts_before_fail : &evtx_test_memcpy_attempts_before_fail;
		test_number          = 0;

		do
		{
			result = message_handle_initialize(
			          &message_handle,
			          &error );

			EVTX_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			result = message_handle_set_software_registry_filename(
			          message_handle,
			          _SYSTEM_STRING( "evtx_test_values.hive" ),
			          &error );

			EVTX_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			*attempts_before_fail = test_number++;

			result = message_handle_open_software_registry_file(
			          message_handle,
			          &error );

			triggered             = ( *attempts_before_fail == -1 );
			*attempts_before_fail = -1;

			if( triggered == 0 )
			{
				EVTX_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );
			}
			if( error != NULL )
			{
				libcerror_error_free(
				 &error );
			}
			message_handle_free(
			 &message_handle,
			 NULL );
		}
		while( triggered != 0 );
	}
#endif /* defined( HAVE_EVTX_TEST_MEMORY ) */

	remove(
	 "evtx_test_values.hive" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( message_handle != NULL )
	{
		message_handle_free(
		 &message_handle,
		 NULL );
	}
	if( file_data != NULL )
	{
		memory_free(
		 file_data );
	}
	remove(
	 "evtx_test_values.hive" );

	return( 0 );
}

/* Tests the message handle functions with registry files that were already closed,
 * missing caches and an unsupported codepage
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_message_handle_damaged_state(
     void )
{
	uint8_t identifier[ 16 ];

	libcerror_error_t *error              = NULL;
	libfcache_cache_t *mui_resource_cache = NULL;
	libfcache_cache_t *resource_cache     = NULL;
	message_handle_t *message_handle      = NULL;
	message_string_t *message_string      = NULL;
	resource_file_t *resource_file        = NULL;
	uint8_t *file_data                    = NULL;
	size_t file_data_size                 = 0;
	int index                             = 0;
	int result                            = 0;

	memory_set(
	 identifier,
	 0,
	 16 );

	file_data = evtx_test_data_generate_registry_file(
	             &file_data_size,
	             &error );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "file_data",
	 file_data );

	result = evtx_test_tools_message_handle_write_file(
	          "evtx_test_state.hive",
	          file_data,
	          file_data_size );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test an unsupported ASCII codepage with the software and system registry file
	 */
	for( index = 0;
	     index < 2;
	     index++ )
	{
		result = message_handle_initialize(
		          &message_handle,
		          &error );

		EVTX_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		message_handle->ascii_codepage = -1;

		if( index == 0 )
		{
			result = message_handle_set_software_registry_filename(
			          message_handle,
			          _SYSTEM_STRING( "evtx_test_state.hive" ),
			          &error );
		}
		else
		{
			result = message_handle_set_system_registry_filename(
			          message_handle,
			          _SYSTEM_STRING( "evtx_test_state.hive" ),
			          &error );
		}
		EVTX_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = message_handle_open_input(
		          message_handle,
		          "System",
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

		result = message_handle_free(
		          &message_handle,
		          &error );

		EVTX_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	/* Test close and free when the REGF files were already closed
	 */
	result = evtx_test_tools_message_handle_initialize_with_registry_file(
	          &message_handle,
	          _SYSTEM_STRING( "evtx_test_state.hive" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = message_handle_open_input(
	          message_handle,
	          "System",
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_file_close(
	          message_handle->software_registry_file->regf_file,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libregf_file_close(
	          message_handle->system_registry_file->regf_file,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = message_handle_close_input(
	          message_handle,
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

	/* Test close without the resource file caches
	 */
	resource_cache     = message_handle->resource_file_cache;
	mui_resource_cache = message_handle->mui_resource_file_cache;

	message_handle->resource_file_cache     = NULL;
	message_handle->mui_resource_file_cache = NULL;

	result = message_handle_close_input(
	          message_handle,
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

	/* Test retrieving a resource file without the resource file cache
	 */
	result = message_handle_get_message_string_from_resource_file(
	          message_handle,
	          _SYSTEM_STRING( "evtx_test_missing.dll" ),
	          21,
	          1,
	          &message_string,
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

	result = message_handle_get_resource_file_by_provider_identifier(
	          message_handle,
	          _SYSTEM_STRING( "evtx_test_missing.dll" ),
	          21,
	          identifier,
	          16,
	          &resource_file,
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

	EVTX_TEST_ASSERT_IS_NULL(
	 "message_string",
	 message_string );

	message_handle->resource_file_cache     = resource_cache;
	message_handle->mui_resource_file_cache = mui_resource_cache;

	resource_cache     = NULL;
	mui_resource_cache = NULL;

	result = message_handle_free(
	          &message_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test free when the REGF files were already closed
	 */
	result = evtx_test_tools_message_handle_initialize_with_registry_file(
	          &message_handle,
	          _SYSTEM_STRING( "evtx_test_state.hive" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = message_handle_open_input(
	          message_handle,
	          "System",
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_file_close(
	          message_handle->software_registry_file->regf_file,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libregf_file_close(
	          message_handle->system_registry_file->regf_file,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = message_handle_free(
	          &message_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "message_handle",
	 message_handle );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	memory_free(
	 file_data );

	remove(
	 "evtx_test_state.hive" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( message_handle != NULL )
	{
		if( resource_cache != NULL )
		{
			message_handle->resource_file_cache     = resource_cache;
			message_handle->mui_resource_file_cache = mui_resource_cache;
		}
		message_handle_free(
		 &message_handle,
		 NULL );
	}
	if( file_data != NULL )
	{
		memory_free(
		 file_data );
	}
	remove(
	 "evtx_test_state.hive" );

	return( 0 );
}

#if !defined( WINAPI )

/* Allocates a system root path, which is normally read from the registry
 * Returns 1 if successful or 0 if not
 */
static int evtx_test_tools_message_handle_set_root_paths(
            message_handle_t *message_handle )
{
	message_handle->system_root_path = system_string_allocate(
	                                    11 );

	message_handle->windows_directory_path = system_string_allocate(
	                                          11 );

	if( ( message_handle->system_root_path == NULL )
	 || ( message_handle->windows_directory_path == NULL ) )
	{
		return( 0 );
	}
	if( ( system_string_copy(
	       message_handle->system_root_path,
	       _SYSTEM_STRING( "C:\\evtxwin" ),
	       11 ) == NULL )
	 || ( system_string_copy(
	       message_handle->windows_directory_path,
	       _SYSTEM_STRING( "C:\\evtxwin" ),
	       11 ) == NULL ) )
	{
		return( 0 );
	}
	message_handle->system_root_path_size       = 11;
	message_handle->windows_directory_path_size = 11;

	return( 1 );
}

/* Retrieves a message string that is only stored in the MUI resource file
 * Returns 1 if successful, 0 if not available or -1 on error
 */
static int evtx_test_tools_message_handle_get_mui_message_string(
            const system_character_t *resource_files_path,
            int use_mui_cache,
            libcerror_error_t **error )
{
	libfcache_cache_t *mui_cache     = NULL;
	message_handle_t *message_handle = NULL;
	message_string_t *message_string = NULL;
	int result                       = -1;

	if( message_handle_initialize(
	     &message_handle,
	     error ) != 1 )
	{
		return( -1 );
	}
	if( evtx_test_tools_message_handle_set_root_paths(
	     message_handle ) == 1 )
	{
		result = 1;

		if( resource_files_path != NULL )
		{
			result = message_handle_set_resource_files_path(
			          message_handle,
			          resource_files_path,
			          error );
		}
		if( use_mui_cache == 0 )
		{
			mui_cache                               = message_handle->mui_resource_file_cache;
			message_handle->mui_resource_file_cache = NULL;
		}
		if( result == 1 )
		{
			result = message_handle_get_message_string(
			          message_handle,
			          _SYSTEM_STRING( "evtx_test_missing.dll;%SystemRoot%\\evtx_test_pe.dll" ),
			          system_string_length(
			           _SYSTEM_STRING( "evtx_test_missing.dll;%SystemRoot%\\evtx_test_pe.dll" ) ),
			          2,
			          &message_string,
			          error );
		}
		if( result == 1 )
		{
			if( ( message_string == NULL )
			 || ( system_string_compare(
			       message_string->string,
			       _SYSTEM_STRING( "A test value\r\n" ),
			       14 ) != 0 ) )
			{
				result = 0;
			}
		}
	}
	if( use_mui_cache == 0 )
	{
		message_handle->mui_resource_file_cache = mui_cache;
	}
	if( message_handle_free(
	     &message_handle,
	     NULL ) != 1 )
	{
		result = -1;
	}
	return( result );
}

/* Tests the resource file path expansion and MUI resource files
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_message_handle_resource_file_directories(
     void )
{
	const char *resource_filenames[ 5 ] = {
		"%SystemRoot%\\evtx_test_pe.dll",
		"%WinDir%\\evtx_test_pe.dll",
		"c:\\evtxwin\\EVTX_TEST_PE.DLL",
		"evtxwin\\evtx_test_pe.dll",
		"evtxwin\\evtx_test_pe.dll" };

	const char *language_strings[ 5 ] = {
		NULL, NULL, NULL, NULL, "en-US" };

	const char *expected_paths[ 5 ] = {
		"./evtxwin/evtx_test_pe.dll",
		"./evtxwin/evtx_test_pe.dll",
		"./evtxwin/evtx_test_pe.dll",
		"./evtxwin/evtx_test_pe.dll",
		"./evtxwin/en-US/evtx_test_pe.dll.mui" };

	const char *unsupported_filenames[ 3 ] = {
		"a\\\\b.dll",
		"a\\.\\b.dll",
		"a\\..\\b.dll" };

	libcerror_error_t *error         = NULL;
	message_handle_t *message_handle = NULL;
	uint8_t *file_data               = NULL;
	char *resource_file_path         = NULL;
	size_t file_data_size            = 0;
	size_t resource_file_path_size   = 0;
	int index                        = 0;
	int result                       = 0;

#if defined( HAVE_EVTX_TEST_MEMORY )
	int *attempts_before_fail        = NULL;
	int function_index               = 0;
	int test_number                  = 0;
	int triggered                    = 0;
#endif

	result = libcpath_path_make_directory(
	          "evtxwin",
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcpath_path_make_directory(
	          "evtxwin/en-US",
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* The resource file has a MUI resource with the file type of a language neutral file,
	 * its message table only contains message identifier 1
	 */
	file_data = evtx_test_data_generate_pe_file(
	             &file_data_size,
	             &error );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "file_data",
	 file_data );

	byte_stream_copy_from_uint32_little_endian(
	 &( file_data[ 0x0200 + 0x0190 ] ),
	 (uint32_t) 0x00000011UL );

	result = evtx_test_tools_message_handle_write_file(
	          "evtxwin/evtx_test_pe.dll",
	          file_data,
	          file_data_size );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* The MUI file contains message identifier 2
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( file_data[ 0x0200 + 0x0444 ] ),
	 (uint32_t) 2 );

	byte_stream_copy_from_uint32_little_endian(
	 &( file_data[ 0x0200 + 0x0448 ] ),
	 (uint32_t) 2 );

	result = evtx_test_tools_message_handle_write_file(
	          "evtxwin/en-US/evtx_test_pe.dll.mui",
	          file_data,
	          file_data_size );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = message_handle_initialize(
	          &message_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = evtx_test_tools_message_handle_set_root_paths(
	          message_handle );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	for( index = 0;
	     index < 5;
	     index++ )
	{
		result = message_handle_get_resource_file_path(
		          message_handle,
		          resource_filenames[ index ],
		          narrow_string_length(
		           resource_filenames[ index ] ),
		          language_strings[ index ],
		          ( language_strings[ index ] == NULL ) ? 0 : 5,
		          &resource_file_path,
		          &resource_file_path_size,
		          &error );

		EVTX_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		EVTX_TEST_ASSERT_IS_NOT_NULL(
		 "resource_file_path",
		 resource_file_path );

		result = narrow_string_compare(
		          resource_file_path,
		          expected_paths[ index ],
		          narrow_string_length(
		           expected_paths[ index ] ) + 1 );

		EVTX_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		memory_free(
		 resource_file_path );

		resource_file_path      = NULL;
		resource_file_path_size = 0;
	}
	for( index = 0;
	     index < 3;
	     index++ )
	{
		result = message_handle_get_resource_file_path(
		          message_handle,
		          unsupported_filenames[ index ],
		          narrow_string_length(
		           unsupported_filenames[ index ] ),
		          NULL,
		          0,
		          &resource_file_path,
		          &resource_file_path_size,
		          &error );

		EVTX_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		EVTX_TEST_ASSERT_IS_NULL(
		 "resource_file_path",
		 resource_file_path );

		EVTX_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	result = message_handle_free(
	          &message_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test retrieving a message string from the MUI file, with and without a resource files path
	 */
	for( index = 0;
	     index < 2;
	     index++ )
	{
		result = evtx_test_tools_message_handle_get_mui_message_string(
		          ( index == 0 ) ? NULL : "evtxwin/..",
		          1,
		          &error );

		EVTX_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		if( error != NULL )
		{
			libcerror_error_free(
			 &error );
		}
	}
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

			result = evtx_test_tools_message_handle_get_mui_message_string(
			          "evtxwin/..",
			          1,
			          &error );

			triggered             = ( *attempts_before_fail == -1 );
			*attempts_before_fail = -1;

			if( triggered == 0 )
			{
				EVTX_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );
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

	/* Test without the MUI resource file cache
	 */
	result = evtx_test_tools_message_handle_get_mui_message_string(
	          NULL,
	          0,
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

	/* Test a MUI file that is not a PE file
	 */
	result = evtx_test_tools_message_handle_write_file(
	          "evtxwin/en-US/evtx_test_pe.dll.mui",
	          file_data,
	          16 );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = evtx_test_tools_message_handle_get_mui_message_string(
	          NULL,
	          1,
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

	memory_free(
	 file_data );

	remove(
	 "evtxwin/en-US/evtx_test_pe.dll.mui" );
	remove(
	 "evtxwin/en-US" );
	remove(
	 "evtxwin/evtx_test_pe.dll" );
	remove(
	 "evtxwin" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( resource_file_path != NULL )
	{
		memory_free(
		 resource_file_path );
	}
	if( message_handle != NULL )
	{
		message_handle_free(
		 &message_handle,
		 NULL );
	}
	if( file_data != NULL )
	{
		memory_free(
		 file_data );
	}
	remove(
	 "evtxwin/en-US/evtx_test_pe.dll.mui" );
	remove(
	 "evtxwin/en-US" );
	remove(
	 "evtxwin/evtx_test_pe.dll" );
	remove(
	 "evtxwin" );

	return( 0 );
}

#endif /* !defined( WINAPI ) */

#if defined( HAVE_EVTX_TEST_MEMORY )

/* Tests setting the registry filenames and directory name with failing memory functions
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_message_handle_set_filename_memory_failures(
     void )
{
	int *attempts_before_fail        = NULL;
	libcerror_error_t *error         = NULL;
	message_handle_t *message_handle = NULL;
	int function_index               = 0;
	int name_index                   = 0;
	int result                       = 0;
	int triggered                    = 0;

	result = message_handle_initialize(
	          &message_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	for( function_index = 0;
	     function_index < 2;
	     function_index++ )
	{
		attempts_before_fail = ( function_index == 0 ) ? &evtx_test_malloc_attempts_before_fail : &evtx_test_memcpy_attempts_before_fail;

		for( name_index = 0;
		     name_index < 3;
		     name_index++ )
		{
			*attempts_before_fail = 0;

			if( name_index == 0 )
			{
				result = message_handle_set_software_registry_filename(
				          message_handle,
				          _SYSTEM_STRING( "evtx_test" ),
				          &error );
			}
			else if( name_index == 1 )
			{
				result = message_handle_set_system_registry_filename(
				          message_handle,
				          _SYSTEM_STRING( "evtx_test" ),
				          &error );
			}
			else
			{
				result = message_handle_set_registry_directory_name(
				          message_handle,
				          _SYSTEM_STRING( "evtx_test" ),
				          &error );
			}
			triggered             = ( *attempts_before_fail == -1 );
			*attempts_before_fail = -1;

			/* The memory function is not called if the compiler replaced it
			 */
			if( triggered == 0 )
			{
				continue;
			}
			EVTX_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			EVTX_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );

			if( name_index == 0 )
			{
				EVTX_TEST_ASSERT_IS_NULL(
				 "message_handle->software_registry_filename",
				 message_handle->software_registry_filename );
			}
			else if( name_index == 1 )
			{
				EVTX_TEST_ASSERT_IS_NULL(
				 "message_handle->system_registry_filename",
				 message_handle->system_registry_filename );
			}
			else
			{
				EVTX_TEST_ASSERT_IS_NULL(
				 "message_handle->registry_directory_name",
				 message_handle->registry_directory_name );
			}
		}
	}
	result = message_handle_free(
	          &message_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( message_handle != NULL )
	{
		message_handle_free(
		 &message_handle,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( HAVE_EVTX_TEST_MEMORY ) */

/* Tests the resource file caches
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_message_handle_resource_file_cache(
     void )
{
	libcerror_error_t *error         = NULL;
	message_handle_t *message_handle = NULL;
	resource_file_t *resource_file   = NULL;
	uint8_t *file_data               = NULL;
	size_t file_data_size            = 0;
	int index                        = 0;
	int result                       = 0;

	file_data = evtx_test_data_generate_pe_file(
	             &file_data_size,
	             &error );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "file_data",
	 file_data );

	result = evtx_test_tools_message_handle_write_file(
	          "evtx_test_cache.dll",
	          file_data,
	          file_data_size );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = message_handle_initialize(
	          &message_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test opening the system registry file without an event log key name
	 */
	result = message_handle_set_system_registry_filename(
	          message_handle,
	          _SYSTEM_STRING( "evtx_test_cache.dll" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = message_handle_open_system_registry_file(
	          message_handle,
	          NULL,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = libcerror_error_matches(
	          error,
	          LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
	          LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	libcerror_error_free(
	 &error );

	/* The caches have 16 entries, the 17th resource file replaces the first
	 */
	for( index = 0;
	     index < 17;
	     index++ )
	{
		result = message_handle_get_resource_file(
		          message_handle,
		          _SYSTEM_STRING( "evtx_test_cache.dll" ),
		          19,
		          _SYSTEM_STRING( "evtx_test_cache.dll" ),
		          &resource_file,
		          &error );

		EVTX_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		resource_file = NULL;

		result = message_handle_get_mui_resource_file(
		          message_handle,
		          _SYSTEM_STRING( "evtx_test_cache.dll" ),
		          19,
		          _SYSTEM_STRING( "evtx_test_cache.dll" ),
		          &resource_file,
		          &error );

		EVTX_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		resource_file = NULL;
	}
	EVTX_TEST_ASSERT_EQUAL_INT(
	 "message_handle->next_resource_file_cache_index",
	 message_handle->next_resource_file_cache_index,
	 1 );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "message_handle->next_mui_resource_file_cache_index",
	 message_handle->next_mui_resource_file_cache_index,
	 1 );

	/* Test retrieving a resource file that is not in the caches
	 */
	result = message_handle_get_resource_file_from_cache(
	          message_handle,
	          _SYSTEM_STRING( "evtx_test_other.dll" ),
	          19,
	          &resource_file,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "resource_file",
	 resource_file );

	result = message_handle_get_mui_resource_file_from_cache(
	          message_handle,
	          _SYSTEM_STRING( "evtx_test_other.dll" ),
	          19,
	          &resource_file,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "resource_file",
	 resource_file );

	result = message_handle_free(
	          &message_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memory_free(
	 file_data );

	remove(
	 "evtx_test_cache.dll" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( message_handle != NULL )
	{
		message_handle_free(
		 &message_handle,
		 NULL );
	}
	if( file_data != NULL )
	{
		memory_free(
		 file_data );
	}
	remove(
	 "evtx_test_cache.dll" );

	return( 0 );
}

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
	 "message_handle_initialize",
	 evtx_test_tools_message_handle_initialize );

	EVTX_TEST_RUN(
	 "message_handle_free",
	 evtx_test_tools_message_handle_free );

	EVTX_TEST_RUN(
	 "message_handle_set_ascii_codepage",
	 evtx_test_tools_message_handle_set_ascii_codepage );

	EVTX_TEST_RUN(
	 "message_handle_set_preferred_language_identifier",
	 evtx_test_tools_message_handle_set_preferred_language_identifier );

	EVTX_TEST_RUN(
	 "message_handle_set_software_registry_filename",
	 evtx_test_tools_message_handle_set_software_registry_filename );

	EVTX_TEST_RUN(
	 "message_handle_set_system_registry_filename",
	 evtx_test_tools_message_handle_set_system_registry_filename );

	EVTX_TEST_RUN(
	 "message_handle_set_registry_directory_name",
	 evtx_test_tools_message_handle_set_registry_directory_name );

	EVTX_TEST_RUN(
	 "message_handle_set_resource_files_path",
	 evtx_test_tools_message_handle_set_resource_files_path );

	EVTX_TEST_RUN(
	 "message_handle_signal_abort",
	 evtx_test_tools_message_handle_signal_abort );

	EVTX_TEST_RUN(
	 "message_handle_close_input",
	 evtx_test_tools_message_handle_close_input );

	EVTX_TEST_RUN(
	 "message_handle_open_software_registry_file",
	 evtx_test_tools_message_handle_open_software_registry_file );

	EVTX_TEST_RUN(
	 "message_handle_open_system_registry_file",
	 evtx_test_tools_message_handle_open_system_registry_file );

	EVTX_TEST_RUN(
	 "message_handle_open_input",
	 evtx_test_tools_message_handle_open_input );

	EVTX_TEST_RUN(
	 "get_resource_file",
	 evtx_test_tools_message_handle_get_resource_file );

	EVTX_TEST_RUN(
	 "get_mui_resource_file",
	 evtx_test_tools_message_handle_get_mui_resource_file );

	EVTX_TEST_RUN(
	 "get_mui_resource_file_from_cache",
	 evtx_test_tools_message_handle_get_mui_resource_file_from_cache );

	EVTX_TEST_RUN(
	 "get_resource_file_by_provider_identifier",
	 evtx_test_tools_message_handle_get_resource_file_by_provider_identifier );

	EVTX_TEST_RUN(
	 "get_message_string",
	 evtx_test_tools_message_handle_get_message_string );

	EVTX_TEST_RUN(
	 "get_message_string_from_resource_file",
	 evtx_test_tools_message_handle_get_message_string_from_resource_file );

	EVTX_TEST_RUN(
	 "get_value_by_event_source",
	 evtx_test_tools_message_handle_get_value_by_event_source );

	EVTX_TEST_RUN(
	 "get_value_by_provider_identifier",
	 evtx_test_tools_message_handle_get_value_by_provider_identifier );

	EVTX_TEST_RUN(
	 "get_resource_file_path",
	 evtx_test_tools_message_handle_get_resource_file_path );

	EVTX_TEST_RUN(
	 "get_resource_file_from_cache",
	 evtx_test_tools_message_handle_get_resource_file_from_cache );

	EVTX_TEST_RUN(
	 "open_input_default_filenames",
	 evtx_test_tools_message_handle_open_input_default_filenames );

	EVTX_TEST_RUN(
	 "message_handle_resolve_messages_memory_failures",
	 evtx_test_tools_message_handle_resolve_messages_memory_failures );

	EVTX_TEST_RUN(
	 "message_handle_registry_values",
	 evtx_test_tools_message_handle_registry_values );

	EVTX_TEST_RUN(
	 "message_handle_resource_files",
	 evtx_test_tools_message_handle_resource_files );

	EVTX_TEST_RUN(
	 "message_handle_argument_errors",
	 evtx_test_tools_message_handle_argument_errors );

	EVTX_TEST_RUN(
	 "message_handle_damaged_registry_values",
	 evtx_test_tools_message_handle_damaged_registry_values );

	EVTX_TEST_RUN(
	 "message_handle_damaged_state",
	 evtx_test_tools_message_handle_damaged_state );

	EVTX_TEST_RUN(
	 "message_handle_resource_file_cache",
	 evtx_test_tools_message_handle_resource_file_cache );

#if !defined( WINAPI )

	EVTX_TEST_RUN(
	 "message_handle_resource_file_directories",
	 evtx_test_tools_message_handle_resource_file_directories );

#endif /* !defined( WINAPI ) */

#if defined( HAVE_EVTX_TEST_MEMORY )

	EVTX_TEST_RUN(
	 "message_handle_set_filename_memory_failures",
	 evtx_test_tools_message_handle_set_filename_memory_failures );

#endif /* defined( HAVE_EVTX_TEST_MEMORY ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}

