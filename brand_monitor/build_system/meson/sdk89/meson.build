foreach spec : header_specs
  headers += [custom_target('prepare-' + spec[1], input : spec[2], output : spec[1],
      command : [py, helper, 'prepare', '@INPUT@', '@OUTPUT@'], depend_files : prep)]
endforeach
