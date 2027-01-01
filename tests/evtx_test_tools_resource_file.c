/*
 * Tools resource_file type test program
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

#include "../evtxtools/resource_file.h"

/* The provider identifier of the synthetic PE resource file manifest
 */
static const uint8_t evtx_test_provider_identifier[ 16 ] = {
	0xbc, 0x3b, 0x88, 0x67, 0x92, 0xd5, 0x02, 0x4d,
	0x8e, 0x29, 0x66, 0x90, 0x7f, 0xcb, 0x07, 0xd6
};

/* An incorrect provider identifier
 */
static const uint8_t evtx_test_incorrect_provider_identifier[ 16 ] = {
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
};

/* Tests the resource_file_initialize function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_resource_file_initialize(
     void )
{
	libcerror_error_t *error        = NULL;
	resource_file_t *resource_file  = NULL;
	int result                      = 0;

#if defined( HAVE_EVTX_TEST_MEMORY )
	int number_of_malloc_fail_tests = 1;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = resource_file_initialize(
	          &resource_file,
	          0x00000409UL,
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

	result = resource_file_free(
	          &resource_file,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "resource_file",
	 resource_file );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = resource_file_initialize(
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

	resource_file = (resource_file_t *) 0x12345678UL;

	result = resource_file_initialize(
	          &resource_file,
	          0x00000409UL,
	          &error );

	resource_file = NULL;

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
		/* Test resource_file_initialize with malloc failing
		 */
		evtx_test_malloc_attempts_before_fail = test_number;

		result = resource_file_initialize(
		          &resource_file,
		          0x00000409UL,
		          &error );

		if( evtx_test_malloc_attempts_before_fail != -1 )
		{
			evtx_test_malloc_attempts_before_fail = -1;

			if( resource_file != NULL )
			{
				resource_file_free(
				 &resource_file,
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
			 "resource_file",
			 resource_file );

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
		/* Test resource_file_initialize with memset failing
		 */
		evtx_test_memset_attempts_before_fail = test_number;

		result = resource_file_initialize(
		          &resource_file,
		          0x00000409UL,
		          &error );

		if( evtx_test_memset_attempts_before_fail != -1 )
		{
			evtx_test_memset_attempts_before_fail = -1;

			if( resource_file != NULL )
			{
				resource_file_free(
				 &resource_file,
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
			 "resource_file",
			 resource_file );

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
	if( resource_file != NULL )
	{
		resource_file_free(
		 &resource_file,
		 NULL );
	}
	return( 0 );
}

/* Tests the resource_file_free function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_resource_file_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = resource_file_free(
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

/* Tests the resource_file_open function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_resource_file_open(
     void )
{
	libcerror_error_t *error       = NULL;
	resource_file_t *resource_file = NULL;
	int result                     = 0;

	/* Test error cases
	 */
	result = resource_file_open(
	          NULL,
	          _SYSTEM_STRING( "non_existing_resource_file" ),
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

	result = resource_file_initialize(
	          &resource_file,
	          0x00000409UL,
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

	result = resource_file_open(
	          resource_file,
	          _SYSTEM_STRING( "non_existing_resource_file" ),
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

	result = resource_file_free(
	          &resource_file,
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
	if( resource_file != NULL )
	{
		resource_file_free(
		 &resource_file,
		 NULL );
	}
	return( 0 );
}

/* Tests the resource_file_close function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_resource_file_close(
     void )
{
	libcerror_error_t *error       = NULL;
	resource_file_t *resource_file = NULL;
	int result                     = 0;

	/* Test error cases
	 */
	result = resource_file_close(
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

	result = resource_file_initialize(
	          &resource_file,
	          0x00000409UL,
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

	result = resource_file_close(
	          resource_file,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = resource_file_free(
	          &resource_file,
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
	if( resource_file != NULL )
	{
		resource_file_free(
		 &resource_file,
		 NULL );
	}
	return( 0 );
}

/* Tests the resource_file_set_name function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_resource_file_set_name(
     void )
{
	libcerror_error_t *error       = NULL;
	resource_file_t *resource_file = NULL;
	int result                     = 0;

	/* Test error cases
	 */
	result = resource_file_set_name(
	          NULL,
	          _SYSTEM_STRING( "test_message_file" ),
	          17,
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

	result = resource_file_initialize(
	          &resource_file,
	          0x00000409UL,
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

	result = resource_file_set_name(
	          resource_file,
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

	result = resource_file_set_name(
	          resource_file,
	          _SYSTEM_STRING( "test_message_file" ),
	          17,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = resource_file_free(
	          &resource_file,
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
	if( resource_file != NULL )
	{
		resource_file_free(
		 &resource_file,
		 NULL );
	}
	return( 0 );
}

/* Tests the resource_file_get_message_table_resource function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_resource_file_get_message_table_resource(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = resource_file_get_message_table_resource(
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

/* Tests the resource_file_get_message_string_from_cache function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_resource_file_get_message_string_from_cache(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = resource_file_get_message_string_from_cache(
	          NULL,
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

/* Tests the resource_file_get_message_string function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_resource_file_get_message_string(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = resource_file_get_message_string(
	          NULL,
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

/* Tests the resource_file_get_mui_resource function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_resource_file_get_mui_resource(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = resource_file_get_mui_resource(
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

/* Tests the resource_file_get_mui_file_type function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_resource_file_get_mui_file_type(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = resource_file_get_mui_file_type(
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

/* Tests the resource_file_get_wevt_manifest function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_resource_file_get_wevt_manifest(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = resource_file_get_wevt_manifest(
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

/* Tests the resource_file_get_provider function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_resource_file_get_provider(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = resource_file_get_provider(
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

/* Tests the resource_file_get_event function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_resource_file_get_event(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = resource_file_get_event(
	          NULL,
	          NULL,
	          0,
	          0x00000000UL,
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

/* Tests the resource_file_get_template_definition function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_resource_file_get_template_definition(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = resource_file_get_template_definition(
	          NULL,
	          NULL,
	          0,
	          0x00000000UL,
	          NULL,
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

/* Tests the resource_file_get_event_message_identifier function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_resource_file_get_event_message_identifier(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = resource_file_get_event_message_identifier(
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

/* Tests the resource file functions with a synthetic PE resource file
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_resource_file_pe_file(
     void )
{
	uint8_t guid_data[ 16 ];

	libcerror_error_t *error                 = NULL;
	resource_file_t *resource_file           = NULL;
	message_string_t *message_string         = NULL;
	libfwevt_manifest_t *wevt_manifest       = NULL;
	libfwevt_provider_t *provider            = NULL;
	libfwevt_event_t *event                  = NULL;
	libfwevt_template_t *template_definition = NULL;
	libwrc_mui_resource_t *mui_resource      = NULL;
	uint8_t *pe_file_data                    = NULL;
	FILE *file_stream                        = NULL;
	size_t pe_file_data_size                 = 0;
	size_t fwrite_count                      = 0;
	uint32_t event_identifier                = 0;
	uint32_t message_identifier              = 0;
	uint32_t mui_file_type                   = 0;
	int fclose_result                        = 0;
	int number_of_events                     = 0;
	int number_of_providers                  = 0;
	int result                               = 0;

#if defined( HAVE_EVTX_TEST_MEMORY )
	int number_of_malloc_fail_tests          = 64;
	int test_number                          = 0;
#endif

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
	               "evtx_test_tools_resource_file_pe.dll",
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

	result = resource_file_initialize(
	          &resource_file,
	          0x00000409UL,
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

	result = resource_file_open(
	          resource_file,
	          _SYSTEM_STRING( "evtx_test_tools_resource_file_pe.dll" ),
	          &error );

	if( error != NULL )
	{
		libcerror_error_backtrace_fprint( error, stderr );
	}
	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = resource_file_get_message_string(
	          resource_file,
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

	EVTX_TEST_ASSERT_EQUAL_UINT32(
	 "message_string->identifier",
	 message_string->identifier,
	 (uint32_t) 0x00000001 );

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
	message_string = NULL;

	result = resource_file_get_message_string(
	          resource_file,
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

	/* Test retrieving the WEVT manifest
	 */
	result = resource_file_get_wevt_manifest(
	          resource_file,
	          &wevt_manifest,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "wevt_manifest",
	 wevt_manifest );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfwevt_manifest_get_number_of_providers(
	          wevt_manifest,
	          &number_of_providers,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "number_of_providers",
	 number_of_providers,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfwevt_manifest_get_provider_by_index(
	          wevt_manifest,
	          0,
	          &provider,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "provider",
	 provider );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfwevt_provider_get_identifier(
	          provider,
	          guid_data,
	          16,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	if( memory_compare(
	     guid_data,
	     evtx_test_provider_identifier,
	     16 ) != 0 )
	{
		EVTX_TEST_ASSERT_EQUAL_INT(
		 "provider identifier",
		 0,
		 1 );
	}
	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfwevt_provider_get_number_of_events(
	          provider,
	          &number_of_events,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "number_of_events",
	 number_of_events,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfwevt_provider_get_event_by_index(
	          provider,
	          0,
	          &event,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "event",
	 event );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfwevt_event_get_identifier(
	          event,
	          &event_identifier,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_EQUAL_UINT32(
	 "event_identifier",
	 event_identifier,
	 (uint32_t) 0x00000001 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfwevt_event_get_message_identifier(
	          event,
	          &message_identifier,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_EQUAL_UINT32(
	 "message_identifier",
	 message_identifier,
	 (uint32_t) 0xb0010001 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfwevt_event_free(
	          &event,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "event",
	 event );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfwevt_provider_free(
	          &provider,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "provider",
	 provider );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfwevt_manifest_free(
	          &wevt_manifest,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "wevt_manifest",
	 wevt_manifest );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test retrieving the provider and event by identifier
	 */
	result = resource_file_get_provider(
	          resource_file,
	          evtx_test_provider_identifier,
	          16,
	          &provider,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "provider",
	 provider );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = resource_file_get_provider(
	          resource_file,
	          evtx_test_incorrect_provider_identifier,
	          16,
	          &provider,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = resource_file_get_event(
	          resource_file,
	          evtx_test_provider_identifier,
	          16,
	          (uint32_t) 0x00000001,
	          &provider,
	          &event,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "provider",
	 provider );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "event",
	 event );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = resource_file_get_event(
	          resource_file,
	          evtx_test_provider_identifier,
	          16,
	          (uint32_t) 0xffffffff,
	          &provider,
	          &event,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = resource_file_get_template_definition(
	          resource_file,
	          evtx_test_provider_identifier,
	          16,
	          (uint32_t) 0x00000001,
	          &provider,
	          &event,
	          &template_definition,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "template_definition",
	 template_definition );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = resource_file_get_event_message_identifier(
	          resource_file,
	          evtx_test_provider_identifier,
	          16,
	          (uint32_t) 0x00000001,
	          &message_identifier,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_EQUAL_UINT32(
	 "message_identifier",
	 message_identifier,
	 (uint32_t) 0xb0010001 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test retrieving the MUI resource
	 */
	result = resource_file_get_mui_resource(
	          resource_file,
	          &mui_resource,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "mui_resource",
	 mui_resource );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libwrc_mui_resource_free(
	          &mui_resource,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "mui_resource",
	 mui_resource );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test retrieving the MUI file type
	 */
	result = resource_file_get_mui_file_type(
	          resource_file,
	          &mui_file_type,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_EQUAL_UINT32(
	 "mui_file_type",
	 mui_file_type,
	 (uint32_t) 0x00000001 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( HAVE_EVTX_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test resource_file_get_wevt_manifest with malloc failing
		 */
		evtx_test_malloc_attempts_before_fail = test_number;

		result = resource_file_get_wevt_manifest(
		          resource_file,
		          &wevt_manifest,
		          &error );

		if( evtx_test_malloc_attempts_before_fail != -1 )
		{
			evtx_test_malloc_attempts_before_fail = -1;

			if( wevt_manifest != NULL )
			{
				libfwevt_manifest_free(
				 &wevt_manifest,
				 NULL );
			}
		}
		if( result != -1 )
		{
			if( wevt_manifest != NULL )
			{
				libfwevt_manifest_free(
				 &wevt_manifest,
				 NULL );
			}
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
		/* Test resource_file_get_mui_resource with malloc failing
		 */
		evtx_test_malloc_attempts_before_fail = test_number;

		result = resource_file_get_mui_resource(
		          resource_file,
		          &mui_resource,
		          &error );

		if( evtx_test_malloc_attempts_before_fail != -1 )
		{
			evtx_test_malloc_attempts_before_fail = -1;

			if( mui_resource != NULL )
			{
				libwrc_mui_resource_free(
				 &mui_resource,
				 NULL );
			}
		}
		if( result != -1 )
		{
			if( mui_resource != NULL )
			{
				libwrc_mui_resource_free(
				 &mui_resource,
				 NULL );
			}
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
		/* Test resource_file_get_provider with malloc failing
		 */
		evtx_test_malloc_attempts_before_fail = test_number;

		result = resource_file_get_provider(
		          resource_file,
		          evtx_test_provider_identifier,
		          sizeof( evtx_test_provider_identifier ),
		          &provider,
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
		/* Test resource_file_get_event with malloc failing
		 */
		evtx_test_malloc_attempts_before_fail = test_number;

		result = resource_file_get_event(
		          resource_file,
		          evtx_test_provider_identifier,
		          sizeof( evtx_test_provider_identifier ),
		          (uint32_t) 0x00000001,
		          &provider,
		          &event,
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
		/* Test resource_file_get_template_definition with malloc failing
		 */
		evtx_test_malloc_attempts_before_fail = test_number;

		result = resource_file_get_template_definition(
		          resource_file,
		          evtx_test_provider_identifier,
		          sizeof( evtx_test_provider_identifier ),
		          (uint32_t) 0x00000001,
		          &provider,
		          &event,
		          &template_definition,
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
		/* Test resource_file_get_event_message_identifier with malloc failing
		 */
		evtx_test_malloc_attempts_before_fail = test_number;

		result = resource_file_get_event_message_identifier(
		          resource_file,
		          evtx_test_provider_identifier,
		          sizeof( evtx_test_provider_identifier ),
		          (uint32_t) 0x00000001,
		          &message_identifier,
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

	result = resource_file_close(
	          resource_file,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = resource_file_free(
	          &resource_file,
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
	if( mui_resource != NULL )
	{
		libwrc_mui_resource_free(
		 &mui_resource,
		 NULL );
	}
	if( wevt_manifest != NULL )
	{
		libfwevt_manifest_free(
		 &wevt_manifest,
		 NULL );
	}
	if( file_stream != NULL )
	{
		fclose(
		 file_stream );
	}
	if( pe_file_data != NULL )
	{
		memory_free(
		 pe_file_data );
	}
	if( resource_file != NULL )
	{
		resource_file_free(
		 &resource_file,
		 NULL );
	}
	return( 0 );
}

/* Writes generated data to a file
 * Returns 1 if successful or 0 if not
 */
static int evtx_test_tools_resource_file_write_file(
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

/* Reads the resources of the synthetic PE resource file
 * Returns 1 if successful, 0 if a resource is not available or -1 on error
 */
static int evtx_test_tools_resource_file_read_resources(
            libcerror_error_t **error )
{
	libfwevt_event_t *event                  = NULL;
	libfwevt_provider_t *provider            = NULL;
	libfwevt_template_t *template_definition = NULL;
	message_string_t *message_string         = NULL;
	resource_file_t *resource_file           = NULL;
	uint32_t file_type                       = 0;
	uint32_t message_identifier              = 0;
	int is_available                         = 1;
	int result                               = 0;

	result = resource_file_initialize(
	          &resource_file,
	          0x00000409UL,
	          error );

	if( result != 1 )
	{
		goto on_error;
	}
	result = resource_file_set_name(
	          resource_file,
	          _SYSTEM_STRING( "evtx_test_scenario.dll" ),
	          system_string_length(
	           _SYSTEM_STRING( "evtx_test_scenario.dll" ) ),
	          error );

	if( result != 1 )
	{
		goto on_error;
	}
	result = resource_file_open(
	          resource_file,
	          _SYSTEM_STRING( "evtx_test_scenario.dll" ),
	          error );

	if( result != 1 )
	{
		goto on_error;
	}
	result = resource_file_get_message_string(
	          resource_file,
	          0x00000001UL,
	          &message_string,
	          error );

	if( result == -1 )
	{
		goto on_error;
	}
	else if( result == 0 )
	{
		is_available = 0;
	}
	result = resource_file_get_mui_file_type(
	          resource_file,
	          &file_type,
	          error );

	if( result == -1 )
	{
		goto on_error;
	}
	else if( result == 0 )
	{
		is_available = 0;
	}
	result = resource_file_get_template_definition(
	          resource_file,
	          evtx_test_provider_identifier,
	          16,
	          1,
	          &provider,
	          &event,
	          &template_definition,
	          error );

	if( result == -1 )
	{
		goto on_error;
	}
	else if( result == 0 )
	{
		is_available = 0;
	}
	if( event != NULL )
	{
		result = libfwevt_event_free(
		          &event,
		          error );

		if( result != 1 )
		{
			goto on_error;
		}
	}
	if( provider != NULL )
	{
		result = libfwevt_provider_free(
		          &provider,
		          error );

		if( result != 1 )
		{
			goto on_error;
		}
	}
	result = resource_file_get_event_message_identifier(
	          resource_file,
	          evtx_test_provider_identifier,
	          16,
	          1,
	          &message_identifier,
	          error );

	if( result == -1 )
	{
		goto on_error;
	}
	else if( result == 0 )
	{
		is_available = 0;
	}
	result = resource_file_close(
	          resource_file,
	          error );

	if( result != 0 )
	{
		goto on_error;
	}
	result = resource_file_free(
	          &resource_file,
	          error );

	if( result != 1 )
	{
		goto on_error;
	}
	return( is_available );

on_error:
	if( event != NULL )
	{
		libfwevt_event_free(
		 &event,
		 NULL );
	}
	if( provider != NULL )
	{
		libfwevt_provider_free(
		 &provider,
		 NULL );
	}
	if( resource_file != NULL )
	{
		resource_file_free(
		 &resource_file,
		 NULL );
	}
	return( -1 );
}

/* Tests reading the resources with failing memory functions
 * Returns 1 if successful or 0 if not
 */
static int evtx_test_tools_resource_file_read_resources_with_failures(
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

	result = evtx_test_tools_resource_file_read_resources(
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

			result = evtx_test_tools_resource_file_read_resources(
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

/* Tests reading the resources of a PE resource file, also with failing memory functions
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_resource_file_read_resources_memory_failures(
     void )
{
	libcerror_error_t *error = NULL;
	uint8_t *pe_file_data    = NULL;
	size_t pe_file_data_size = 0;
	int result               = 0;

	pe_file_data = evtx_test_data_generate_pe_file(
	                &pe_file_data_size,
	                &error );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "pe_file_data",
	 pe_file_data );

	result = evtx_test_tools_resource_file_write_file(
	          "evtx_test_scenario.dll",
	          pe_file_data,
	          pe_file_data_size );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = evtx_test_tools_resource_file_read_resources_with_failures();

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	remove(
	 "evtx_test_scenario.dll" );

	memory_free(
	 pe_file_data );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	remove(
	 "evtx_test_scenario.dll" );

	if( pe_file_data != NULL )
	{
		memory_free(
		 pe_file_data );
	}
	return( 0 );
}

/* Tests the argument checks of the resource file functions
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_resource_file_argument_errors(
     void )
{
	uint8_t identifier[ 16 ];

	libcerror_error_t *error                 = NULL;
	libfwevt_event_t *event                  = NULL;
	libfwevt_provider_t *provider            = NULL;
	libfwevt_template_t *template_definition = NULL;
	resource_file_t *resource_file           = NULL;
	int result                               = 0;

	result = resource_file_initialize(
	          &resource_file,
	          0x00000409UL,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = resource_file_set_name(
	          resource_file,
	          _SYSTEM_STRING( "a.dll" ),
	          (size_t) SSIZE_MAX + 1,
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

	result = resource_file_get_message_table_resource(
	          resource_file,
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

	result = resource_file_get_message_string_from_cache(
	          resource_file,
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

	result = resource_file_get_message_string(
	          resource_file,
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

	result = resource_file_get_mui_resource(
	          resource_file,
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

	result = resource_file_get_wevt_manifest(
	          resource_file,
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

	result = resource_file_get_event(
	          resource_file,
	          identifier,
	          16,
	          1,
	          NULL,
	          &event,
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

	result = resource_file_get_event(
	          resource_file,
	          identifier,
	          16,
	          1,
	          &provider,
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

	result = resource_file_get_template_definition(
	          resource_file,
	          identifier,
	          16,
	          1,
	          NULL,
	          &event,
	          &template_definition,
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

	result = resource_file_get_template_definition(
	          resource_file,
	          identifier,
	          16,
	          1,
	          &provider,
	          NULL,
	          &template_definition,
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

	/* Test functions that require a closed resource file
	 */
	resource_file->is_open = 1;

	result = resource_file_open(
	          resource_file,
	          _SYSTEM_STRING( "a.dll" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = libcerror_error_matches(
	          error,
	          LIBCERROR_ERROR_DOMAIN_RUNTIME,
	          LIBCERROR_RUNTIME_ERROR_VALUE_ALREADY_SET );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	libcerror_error_free(
	 &error );

	result = resource_file_set_name(
	          resource_file,
	          _SYSTEM_STRING( "a.dll" ),
	          5,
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

	resource_file->is_open = 0;

	result = resource_file_free(
	          &resource_file,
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
	if( resource_file != NULL )
	{
		resource_file->is_open = 0;

		resource_file_free(
		 &resource_file,
		 NULL );
	}
	return( 0 );
}

/* A change of the resource section of the synthetic PE file and the expected result of a function
 */
struct evtx_test_tools_resource_file_variant
{
	/* The offset, relative to the start of the resource section, and the value to write
	 */
	size_t offset;
	uint32_t value;

	/* The offset of a second resource node entry to write or 0 if not used
	 */
	size_t entry_offset;

	/* The function to call, the indexes are defined by the switch in the test
	 */
	int function_index;

	/* The expected result of the function
	 */
	int expected_result;
};

/* Tests reading damaged and incomplete resources
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_resource_file_damaged_resources(
     void )
{
	struct evtx_test_tools_resource_file_variant variants[ 22 ] = {
		{ 0x0102, 0x00450058UL, 0, 3, 0 },	/* WEVT_TEMPLATE resource missing */
		{ 0x0102, 0x00450058UL, 0, 4, 0 },
		{ 0x0102, 0x00450058UL, 0, 5, 0 },
		{ 0x0102, 0x00450058UL, 0, 6, 0 },
		{ 0x0102, 0x00450058UL, 0, 7, 0 },
		{ 0x0122, 0x00550058UL, 0, 1, 0 },	/* MUI resource missing */
		{ 0x0122, 0x00550058UL, 0, 2, 0 },
		{ 0x0018, 0x0000000cUL, 0, 0, 0 },	/* message table resource missing */
		{ 0x0018, 0x0000000cUL, 0, 8, 0 },
		{ 0x00ac, 0x00020000UL, 0x00b8, 0, 1 },	/* message table with two entries in the resource node */
		{ 0x00e4, 0x00000000UL, 0, 0, -1 },	/* empty message table */
		{ 0x0440, 0x7fffffffUL, 0, 8, -1 },	/* message table with too many entries */
		{ 0x004c, 0x00020000UL, 0x0058, 3, 1 },	/* WEVT template with two entries in the resource node */
		{ 0x0094, 0x00000000UL, 0, 3, -1 },	/* empty WEVT template */
		{ 0x0220, 0x00000000UL, 0, 3, -1 },	/* unsupported WEVT template signature */
		{ 0x0220, 0x00000000UL, 0, 4, -1 },
		{ 0x0220, 0x00000000UL, 0, 5, -1 },
		{ 0x0220, 0x00000000UL, 0, 6, -1 },
		{ 0x0220, 0x00000000UL, 0, 7, -1 },
		{ 0x015c, 0x00000000UL, 0, 1, -1 },	/* empty MUI resource */
		{ 0x0180, 0x00000000UL, 0, 1, -1 },	/* unsupported MUI signature */
		{ 0x0180, 0x00000000UL, 0, 2, -1 }
	};

	libcerror_error_t *error                       = NULL;
	libfwevt_event_t *event                        = NULL;
	libfwevt_manifest_t *wevt_manifest             = NULL;
	libfwevt_provider_t *provider                  = NULL;
	libfwevt_template_t *template_definition       = NULL;
	libwrc_message_table_resource_t *message_table = NULL;
	libwrc_mui_resource_t *mui_resource            = NULL;
	message_string_t *message_string               = NULL;
	resource_file_t *resource_file                 = NULL;
	uint8_t *file_data                             = NULL;
	size_t file_data_size                          = 0;
	uint32_t file_type                             = 0;
	uint32_t message_identifier                    = 0;
	int result                                     = 0;
	int variant                                    = 0;

	for( variant = 0;
	     variant < 22;
	     variant++ )
	{
		file_data = evtx_test_data_generate_pe_file(
		             &file_data_size,
		             &error );

		EVTX_TEST_ASSERT_IS_NOT_NULL(
		 "file_data",
		 file_data );

		byte_stream_copy_from_uint32_little_endian(
		 &( file_data[ 0x0200 + variants[ variant ].offset ] ),
		 variants[ variant ].value );

		/* Add a second entry, with identifier 2, to a resource node
		 */
		if( variants[ variant ].entry_offset != 0 )
		{
			byte_stream_copy_from_uint32_little_endian(
			 &( file_data[ 0x0200 + variants[ variant ].entry_offset ] ),
			 (uint32_t) 2 );

			byte_stream_copy_from_uint32_little_endian(
			 &( file_data[ 0x0200 + variants[ variant ].entry_offset + 4 ] ),
			 (uint32_t) ( ( variants[ variant ].entry_offset < 0x0080 ) ? 0x00000090UL : 0x000000e0UL ) );
		}

		result = evtx_test_tools_resource_file_write_file(
		          "evtx_test_damaged.dll",
		          file_data,
		          file_data_size );

		EVTX_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		memory_free(
		 file_data );

		file_data = NULL;

		result = resource_file_initialize(
		          &resource_file,
		          0x00000409UL,
		          &error );

		EVTX_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = resource_file_open(
		          resource_file,
		          _SYSTEM_STRING( "evtx_test_damaged.dll" ),
		          &error );

		EVTX_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		switch( variants[ variant ].function_index )
		{
			case 0:
				result = resource_file_get_message_table_resource(
				          resource_file,
				          &message_table,
				          &error );
				break;

			case 1:
				result = resource_file_get_mui_resource(
				          resource_file,
				          &mui_resource,
				          &error );
				break;

			case 2:
				result = resource_file_get_mui_file_type(
				          resource_file,
				          &file_type,
				          &error );
				break;

			case 3:
				result = resource_file_get_wevt_manifest(
				          resource_file,
				          &wevt_manifest,
				          &error );
				break;

			case 4:
				result = resource_file_get_provider(
				          resource_file,
				          evtx_test_provider_identifier,
				          16,
				          &provider,
				          &error );
				break;

			case 5:
				result = resource_file_get_event(
				          resource_file,
				          evtx_test_provider_identifier,
				          16,
				          1,
				          &provider,
				          &event,
				          &error );
				break;

			case 6:
				result = resource_file_get_template_definition(
				          resource_file,
				          evtx_test_provider_identifier,
				          16,
				          1,
				          &provider,
				          &event,
				          &template_definition,
				          &error );
				break;

			case 7:
				result = resource_file_get_event_message_identifier(
				          resource_file,
				          evtx_test_provider_identifier,
				          16,
				          1,
				          &message_identifier,
				          &error );
				break;

			default:
				result = resource_file_get_message_string(
				          resource_file,
				          1,
				          &message_string,
				          &error );
				break;
		}
		EVTX_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 variants[ variant ].expected_result );

		if( variants[ variant ].expected_result == -1 )
		{
			EVTX_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
		EVTX_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		EVTX_TEST_ASSERT_IS_NULL(
		 "provider",
		 provider );

		EVTX_TEST_ASSERT_IS_NULL(
		 "event",
		 event );

		result = resource_file_free(
		          &resource_file,
		          &error );

		EVTX_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		/* The manifest and resources are owned by the caller
		 */
		if( wevt_manifest != NULL )
		{
			result = libfwevt_manifest_free(
			          &wevt_manifest,
			          &error );

			EVTX_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );
		}
		if( message_table != NULL )
		{
			result = libwrc_message_table_resource_free(
			          &message_table,
			          &error );

			EVTX_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );
		}
		if( mui_resource != NULL )
		{
			result = libwrc_mui_resource_free(
			          &mui_resource,
			          &error );

			EVTX_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );
		}
	}
	remove(
	 "evtx_test_damaged.dll" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( wevt_manifest != NULL )
	{
		libfwevt_manifest_free(
		 &wevt_manifest,
		 NULL );
	}
	if( event != NULL )
	{
		libfwevt_event_free(
		 &event,
		 NULL );
	}
	if( provider != NULL )
	{
		libfwevt_provider_free(
		 &provider,
		 NULL );
	}
	if( message_table != NULL )
	{
		libwrc_message_table_resource_free(
		 &message_table,
		 NULL );
	}
	if( mui_resource != NULL )
	{
		libwrc_mui_resource_free(
		 &mui_resource,
		 NULL );
	}
	if( resource_file != NULL )
	{
		resource_file_free(
		 &resource_file,
		 NULL );
	}
	if( file_data != NULL )
	{
		memory_free(
		 file_data );
	}
	remove(
	 "evtx_test_damaged.dll" );

	return( 0 );
}

/* Tests closing a resource file of which the parts were already closed or are missing
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_resource_file_close_damaged_state(
     void )
{
	libcerror_error_t *error       = NULL;
	resource_file_t *resource_file = NULL;
	uint8_t *file_data             = NULL;
	size_t file_data_size          = 0;
	int result                     = 0;

	file_data = evtx_test_data_generate_pe_file(
	             &file_data_size,
	             &error );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "file_data",
	 file_data );

	result = evtx_test_tools_resource_file_write_file(
	          "evtx_test_close.dll",
	          file_data,
	          file_data_size );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = resource_file_initialize(
	          &resource_file,
	          0x00000409UL,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = resource_file_open(
	          resource_file,
	          _SYSTEM_STRING( "evtx_test_close.dll" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libexe_file_close(
	          resource_file->exe_file,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libwrc_stream_close(
	          resource_file->resource_stream,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Closing the executable file and resource stream fails since they were already closed
	 */
	result = resource_file_free(
	          &resource_file,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "resource_file",
	 resource_file );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	memory_free(
	 file_data );

	remove(
	 "evtx_test_close.dll" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( resource_file != NULL )
	{
		resource_file_free(
		 &resource_file,
		 NULL );
	}
	if( file_data != NULL )
	{
		memory_free(
		 file_data );
	}
	remove(
	 "evtx_test_close.dll" );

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
	 "resource_file_initialize",
	 evtx_test_tools_resource_file_initialize );

	EVTX_TEST_RUN(
	 "resource_file_free",
	 evtx_test_tools_resource_file_free );

	EVTX_TEST_RUN(
	 "open",
	 evtx_test_tools_resource_file_open );

	EVTX_TEST_RUN(
	 "close",
	 evtx_test_tools_resource_file_close );

	EVTX_TEST_RUN(
	 "set_name",
	 evtx_test_tools_resource_file_set_name );

	EVTX_TEST_RUN(
	 "get_message_table_resource",
	 evtx_test_tools_resource_file_get_message_table_resource );

	EVTX_TEST_RUN(
	 "get_message_string_from_cache",
	 evtx_test_tools_resource_file_get_message_string_from_cache );

	EVTX_TEST_RUN(
	 "get_message_string",
	 evtx_test_tools_resource_file_get_message_string );

	EVTX_TEST_RUN(
	 "get_mui_resource",
	 evtx_test_tools_resource_file_get_mui_resource );

	EVTX_TEST_RUN(
	 "get_mui_file_type",
	 evtx_test_tools_resource_file_get_mui_file_type );

	EVTX_TEST_RUN(
	 "get_wevt_manifest",
	 evtx_test_tools_resource_file_get_wevt_manifest );

	EVTX_TEST_RUN(
	 "get_provider",
	 evtx_test_tools_resource_file_get_provider );

	EVTX_TEST_RUN(
	 "get_event",
	 evtx_test_tools_resource_file_get_event );

	EVTX_TEST_RUN(
	 "get_template_definition",
	 evtx_test_tools_resource_file_get_template_definition );

	EVTX_TEST_RUN(
	 "get_event_message_identifier",
	 evtx_test_tools_resource_file_get_event_message_identifier );

	EVTX_TEST_RUN(
	 "pe_file",
	 evtx_test_tools_resource_file_pe_file );

	EVTX_TEST_RUN(
	 "resource_file_read_resources_memory_failures",
	 evtx_test_tools_resource_file_read_resources_memory_failures );

	EVTX_TEST_RUN(
	 "resource_file_argument_errors",
	 evtx_test_tools_resource_file_argument_errors );

	EVTX_TEST_RUN(
	 "resource_file_damaged_resources",
	 evtx_test_tools_resource_file_damaged_resources );

	EVTX_TEST_RUN(
	 "resource_file_close_damaged_state",
	 evtx_test_tools_resource_file_close_damaged_state );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}

