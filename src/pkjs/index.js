var Clay = require('pebble-clay');

var clayConfig = [
  {
    type: 'section',
    items: [
      { type: 'heading', defaultValue: 'Display' },
      {
        type: 'select',
        messageKey: 'DateFormatMDY',
        label: 'Date format',
        defaultValue: '0',
        options: [
          { label: 'dd/MM/yyyy', value: '0' },
          { label: 'MM/dd/yyyy', value: '1' }
        ]
      },
      {
        type: 'toggle',
        messageKey: 'InkEffect',
        label: 'Ink effect',
        defaultValue: true
      }
    ]
  },
  { type: 'submit', defaultValue: 'Save' }
];

var clay = new Clay(clayConfig);