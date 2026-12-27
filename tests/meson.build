catch2_dep = dependency('catch2-with-main', required: true)

srcdir = '../src'
unittest_src = []
foreach src : gamescope_core_src + ['Script/Script.cpp', 'convar_script.cpp']
	unittest_src += srcdir / src
endforeach

gamescope_tests = executable(
	'gamescope_tests',
	unittest_src + ['../src/color_helpers.cpp', 'test_color_helpers.cpp', 'test_convar.cpp', 'test_focus_placement.cpp', 'test_mangoapp_config.cpp', 'test_mangoapp_control.cpp', 'test_mode_list.cpp', 'test_present_timing_schedule.cpp', 'test_process.cpp', 'test_swapchain_wire.cpp', 'test_upscale.cpp', 'test_utils_commit_queue.cpp', 'test_utils_parsers.cpp', 'test_utils_string.cpp', 'test_utils_vblank_schedule.cpp', 'test_vrclient_detect.cpp'] + swapchain_client_src + limiter_client_src + [swapchain_server_header],
	include_directories: [srcdir, sol2_include],
	dependencies: [catch2_dep, luajit_dep, cap_dep, drm_dep, glm_dep, vulkan_dep, wlroots_dep, dep_wayland, wayland_server],
	cpp_args: gamescope_cpp_args,
)

reaper_test_helper = executable('reaper_test_helper', 'reaper_test_helper.cpp')

test('convar', gamescope_tests, args: ['[convar]'])
test('color_helpers', gamescope_tests, args: ['[color_helpers]'])
test('focus_placement', gamescope_tests, args: ['[focus_placement]'])
test('mangoapp_config', gamescope_tests, args: ['[mangoapp_config]'])
test('mangoapp_control', gamescope_tests, args: ['[mangoapp_control]'])
test('mode_list', gamescope_tests, args: ['[mode_list]'])
test('present_timing_schedule', gamescope_tests, args: ['[present_timing_schedule]'])
test('swapchain_wire', gamescope_tests, args: ['[swapchain_wire]'])
test('upscale', gamescope_tests, args: ['[upscale]'])
test('utils/commit_queue', gamescope_tests, args: ['[commit_queue]'])
test('utils/parsers', gamescope_tests, args: ['[parsers]'])
test('utils/process', gamescope_tests, args: ['[process]'], depends: [reaper_test_helper])
test('utils/string', gamescope_tests, args: ['[string]'])
test('utils/vblank_schedule', gamescope_tests, args: ['[vblank_schedule]'])
test('vrclient_detect', gamescope_tests, args: ['[vrclient_detect]'])

if get_option('enable_gamescope_wsi_layer')
	present_timing_layer_tests = executable(
		'present_timing_layer_tests',
		['test_present_timing.cpp', 'test_present_timing_layer.cpp', protocols_client_src, swapchain_server_header],
		dependencies: [catch2_dep, vkroots_dep, vulkan_dep, dep_xcb, dep_x11, dep_x11_xcb, glm_dep, wayland_client, wayland_server],
	)
	test('present_timing', present_timing_layer_tests, args: ['[present_timing]'])
	test('present_timing_layer', present_timing_layer_tests, args: ['[present_timing_layer]'])
endif

mygs_output_mode_test = executable('mygs_output_mode_test', 'test_mygs_output_mode.cpp')
test('mygs_output_mode', mygs_output_mode_test)

mygs_crash_test = executable('mygs_crash_test', 'test_mygs_crash.cpp')
test('mygs_crash', mygs_crash_test)

mygs_cursor_test = executable('mygs_cursor_test', 'test_mygs_cursor.cpp', include_directories: srcdir)
test('mygs_cursor', mygs_cursor_test)

mygs_identity_test = executable('mygs_identity_test', 'test_mygs_identity.cpp')
test('mygs_identity', mygs_identity_test)
mygs_rate_test = executable('mygs_rate_test', 'test_mygs_rate.cpp')
test('mygs_rate', mygs_rate_test)

mygs_dmabuf_feedback_test = executable('mygs_dmabuf_feedback_test', 'test_mygs_dmabuf_feedback.cpp')
test('mygs_dmabuf_feedback', mygs_dmabuf_feedback_test)

mygs_cross_gpu_test = executable('mygs_cross_gpu_test', 'test_mygs_cross_gpu.cpp')
test('mygs_cross_gpu', mygs_cross_gpu_test)

mygs_follow_window_test = executable('mygs_follow_window_test', 'test_mygs_follow_window.cpp')
test('mygs_follow_window', mygs_follow_window_test)
mygs_ready_size_test = executable('mygs_ready_size_test', 'test_mygs_ready_size.cpp')
test('mygs_ready_size', mygs_ready_size_test)
mygs_frame_test = executable('mygs_frame_test', 'test_mygs_frame.cpp')
test('mygs_frame', mygs_frame_test)

mygs_wine_wayland_test = executable('mygs_wine_wayland_test', 'test_mygs_wine_wayland.cpp')
test('mygs_wine_wayland', mygs_wine_wayland_test)
mygs_tree_surfaces_test = executable('mygs_tree_surfaces_test', 'test_mygs_tree_surfaces.cpp')
test('mygs_tree_surfaces', mygs_tree_surfaces_test)

mygs_remote_test = executable('mygs_remote_test', 'test_mygs_remote.cpp')
test('mygs_remote', mygs_remote_test)

mygs_pipewire_thread_test = executable('mygs_pipewire_thread_test', 'test_mygs_pipewire_thread.cpp')
test('mygs_pipewire_thread', mygs_pipewire_thread_test, args: [files('../src/pipewire.cpp')])

mygs_fullscreen_output_test = executable('mygs_fullscreen_output_test', 'test_mygs_fullscreen_output.cpp')
test('mygs_fullscreen_output', mygs_fullscreen_output_test)

mygs_highlight_test = executable('mygs_highlight_test', 'test_mygs_highlight.cpp',
  '../src/mygs_highlight.cpp', '../src/mygs_highlight_render.cpp',
  dependencies: [dependency('yyjson')])
test('mygs_highlight', mygs_highlight_test)
