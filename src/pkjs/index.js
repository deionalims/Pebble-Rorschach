const Clay = require('pebble-clay');

const clayConfig = [
  {
    type: 'section',
    items: [
      {
        type: 'heading',
        defaultValue: 'Affichage'
      },
      {
        type: 'select',
        messageKey: 'DateFormatMDY',
        label: 'Format de la date',
        defaultValue: '0',
          options: [
            { label: 'dd/MM/yyyy', value: '0' },
            { label: 'MM/dd/yyyy', value: '1' }
          ]
      },
      {
        type: 'toggle',
        messageKey: 'InkEffect',
        label: "Effet d'encre",
        defaultValue: true
      }
    ]
  },
{
  type: 'submit',
  defaultValue: 'Enregistrer'
}
];

const clay = new Clay(clayConfig);
