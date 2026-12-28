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
        type: 'select',
        messageKey: 'Readability',
        label: 'Readability',
        defaultValue: '1',
        options: [
          { label: 'Easy', value: '0' },
          { label: 'Hard', value: '1' }
        ]
      },
      {
        type: 'toggle',
        messageKey: 'InkEffect',
        label: 'Ink effect',
        defaultValue: true
      },
      {
        type: 'toggle',
        messageKey: 'DarkBackground',
        label: 'Dark background',
        defaultValue: false
      }
    ]
  },
  { type: 'submit', defaultValue: 'Save' }
];

var clay = new Clay(clayConfig);